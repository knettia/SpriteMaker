#include "view.hpp"

#include "core/tool.hpp"

namespace sprite_maker
{

canvas_view_t::canvas_view_t(QWidget *parent,
                             std::shared_ptr<canvas_document_t> &document)
:
	QOpenGLWidget(parent),
	document_(document)
{
	setMouseTracking(true);
	setFocusPolicy(Qt::StrongFocus);

	this->zoom_ = static_cast<float>(document_->height()); // Show entire height by default

	connect(&refresh_timer_, &QTimer::timeout, this, QOverload<>::of(&canvas_view_t::update));
	refresh_timer_.start(16);
}

canvas_view_t::~canvas_view_t()
{
	makeCurrent();

	glDeleteVertexArrays(1, &vao_);
	glDeleteBuffers(1, &vbo_);
	glDeleteBuffers(1, &ebo_);

	if (canvas_texture_ != 0) glDeleteTextures(1, &canvas_texture_);

	delete shader_program_;

	doneCurrent();
}

void
canvas_view_t::keyPressEvent(QKeyEvent *event)
{
	if ((event->modifiers() & Qt::ControlModifier) or
	    (event->modifiers() & Qt::MetaModifier))
	{
		switch (event->key())
		{
		case Qt::Key_Z:
			if (event->modifiers() & Qt::ShiftModifier) emit this->redo_command();
			else emit this->undo_command();

			event->accept();
			return;

		case Qt::Key_Y:
			emit this->redo_command();

			event->accept();
			return;

		default:
			break;
		}
	}

	QOpenGLWidget::keyPressEvent(event);
}

void
canvas_view_t::initializeGL()
{
	initializeOpenGLFunctions();

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_MULTISAMPLE);
	glDisable(GL_DEPTH_TEST);

	glClearColor(0.1f,
	             0.2f,
	             0.3f,
	             1.0f);

	static std::string vertex_shader_src =
	R"(#version 330 core
	layout (location = 0) in vec2 a_position;
	layout (location = 1) in vec2 a_tex_coord;

	out vec2 frag_uv;

	uniform mat4 transform;
	uniform mat4 projection;
	uniform mat4 view;

	void main()
	{
		gl_Position = projection * view * (transform * vec4(a_position, 0.0, 1.0));
		frag_uv = a_tex_coord;
	})";

	static std::string fragment_shader_src =
	R"(#version 330 core

	in vec2 frag_uv;
	out vec4 out_color;

	uniform sampler2D tex;

	void main()
	{
		vec2 screen_pos = gl_FragCoord.xy;

		const float tile_size = 8.0;

		vec2 tile_coord = floor(screen_pos / tile_size);
		float checker = mod(tile_coord.x + tile_coord.y, 2.0);

		vec3 background_colour = mix(vec3(0.85), vec3(0.65), checker); // light/dark grey

		vec4 texel = texture(tex, vec2(frag_uv.x, 1.0 - frag_uv.y));

		out_color = mix(vec4(background_colour, 1.0), texel, texel.a);
	})";


	shader_program_ = new QGLShaderProgram();
	shader_program_->addShaderFromSourceCode(QGLShader::Vertex, vertex_shader_src.data());
	shader_program_->addShaderFromSourceCode(QGLShader::Fragment, fragment_shader_src.data());
	shader_program_->link();

	std::vector<float> vertices =
	{
		-0.5f, -0.5f, 0.0f, 0.0f,
		 0.5f, -0.5f, 1.0f, 0.0f,
		 0.5f,  0.5f, 1.0f, 1.0f,
		-0.5f,  0.5f, 0.0f, 1.0f
	};

	std::vector<unsigned int> indices =
	{
		0, 1, 2,
		2, 3, 0
	};

	glGenVertexArrays(1, &vao_);
	glGenBuffers(1, &vbo_);
	glGenBuffers(1, &ebo_);

	glBindVertexArray(vao_);

	glBindBuffer(GL_ARRAY_BUFFER, vbo_);
	glBufferData(GL_ARRAY_BUFFER,
	             vertices.size() * sizeof(float),
	             vertices.data(),
	             GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
	             indices.size() * sizeof(unsigned int),
	             indices.data(),
	             GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT,
			      GL_FALSE, 4 * sizeof(float),
			      nullptr);

	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1,
	                      2,
	                      GL_FLOAT,
	                      GL_FALSE,
	                      4 * sizeof(float),
	                      reinterpret_cast<void *>(2 * sizeof(float)));

	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);


	// outline:
	timer_.start();

	static const std::string outline_fragment_shader =
	R"(#version 330 core
	in vec2 frag_uv;
	out vec4 out_color;

	uniform sampler2D outline_mask;

	uniform float time;
	uniform float dash_size;
	uniform float thickness; // can be 0

	void main()
	{
		vec2 texel_size = 1.0 / textureSize(outline_mask, 0);
		vec2 offset = texel_size * 0.1;

		float alpha = texture(outline_mask, frag_uv).a;

		if (alpha < 0.5)
		{
			discard;
		}

		bool edge = false;

		// Expand the search area based on size, but use a small fixed offset for detection
		for (int y = -int(thickness); y <= int(thickness); ++y)
		{
			for (int x = -int(thickness); x <= int(thickness); ++x)
			{
				if (x == 0 && y == 0)
				{
					continue;
				}

				vec2 dir = vec2(x, y);
				vec2 sample_uv = frag_uv + dir * offset;

				if (texture(outline_mask, sample_uv).a < 0.5)
				{
					edge = true;
				}
			}
		}

		if (!edge)
		{
			discard;
		}

		float coord = mod(gl_FragCoord.x + gl_FragCoord.y + time * 60.0, dash_size);

		if (coord > dash_size / 2) out_color = vec4(0.0, 0.0, 0.0, 1.0);
		else out_color = vec4(1.0, 1.0, 1.0, 1.0);

	})";

	outline_shader_program_ = new QGLShaderProgram();
	outline_shader_program_->addShaderFromSourceCode(QGLShader::Vertex, vertex_shader_src.c_str());
	outline_shader_program_->addShaderFromSourceCode(QGLShader::Fragment, outline_fragment_shader.c_str());
	outline_shader_program_->link();
}

void
canvas_view_t::resizeGL(int width, int height)
{
	glViewport(0, 0, width, height);
}

void
canvas_view_t::paintGL()
{
	// clear
	glClearColor(0.88f, 0.88f, 0.88f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// canvas
	if (canvas_texture_ == 0) return;

	const float aspect = static_cast<float>(width()) / static_cast<float>(height());

	const auto half_height = zoom_ / 2.0f;
	const auto half_width = (zoom_ * aspect) / 2.0f;

	QMatrix4x4 projection;
	projection.ortho(-half_width, half_width, -half_height, half_height, 0.0f, 1000.0f); // Note: Y flipped for top-left origin
	
	QMatrix4x4 scale;
	scale.scale(document_->width(), document_->height());

	QMatrix4x4 translate;
	translate.translate(0, 0);
	
	QMatrix4x4 transform = scale * translate;

	QMatrix4x4 view;
	view.translate(pan_offset_.x(), -pan_offset_.y());

	shader_program_->bind();
	shader_program_->setUniformValue("tex", 0);
	shader_program_->setUniformValue("projection", projection);
	shader_program_->setUniformValue("view", view);
	shader_program_->setUniformValue("transform", transform);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, canvas_texture_);

	glBindVertexArray(vao_);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);
	
	shader_program_->release();

	// outline
	QMatrix4x4 outline_scale;
	outline_scale.scale(this->outline_scale_.width(), this->outline_scale_.height());

	QMatrix4x4 outline_translate;
	outline_translate.translate(this->last_mouse_pos_.x(), this->last_mouse_pos_.y());
	
	QMatrix4x4 outline_transform = outline_translate * outline_scale;

	outline_shader_program_->bind();
	outline_shader_program_->setUniformValue("outline_mask", 0);
	outline_shader_program_->setUniformValue("projection", projection);
	outline_shader_program_->setUniformValue("view", view);
	outline_shader_program_->setUniformValue("transform", outline_transform);
	outline_shader_program_->setUniformValue("time", static_cast<float>(timer_.elapsed() / 1000.0));
	outline_shader_program_->setUniformValue("dash_size", 25.0f);

	float base_zoom = 10.0f;
	float exponent = 1.1f;

	float growth = std::pow(this->zoom_ / base_zoom, exponent);
	float thickness = std::min(growth, 10.0f);

	outline_shader_program_->setUniformValue("thickness", thickness);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, this->outline_texture_);

	glBindVertexArray(vao_);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);

	outline_shader_program_->release();

	emit this->outline_data_request(this->last_mouse_pos_);
}

void
canvas_view_t::mousePressEvent(QMouseEvent *event)
{
	this->setFocus();

	auto pixel_pos = this->widget_to_image(event->pos());

	if (not this->is_pixel_in_document(pixel_pos))
	{
		this->is_drawing_ = false;
		return;
	}

	this->is_drawing_outside_canvas_ = false;

	if (this->is_drawing_) emit this->tool_action_end();
	else this->is_drawing_ = true;


	if (event->button() == Qt::LeftButton)
	{
		emit this->tool_action_begin(tool_action_kind_t::LeftClick,
		                             pixel_pos);
	}
	else if (event->button() == Qt::RightButton)
	{
		emit this->tool_action_begin(tool_action_kind_t::RightClick,
		                             pixel_pos);
	}

	this->update_texture();
}

void
canvas_view_t::mouseReleaseEvent(QMouseEvent *event)
{
	this->is_drawing_ = false;

	emit this->tool_action_end();

	this->update_texture();
}

void
canvas_view_t::mouseMoveEvent(QMouseEvent *event)
{
	auto pos = event->pos();

	this->last_mouse_pos_ = this->widget_to_world(pos);

	if (not this->is_drawing_)
	{
		update();
		return;
	}

	if (pos.x() < 0 or pos.y() < 0) return;
	if (pos.x() > this->width() or pos.y() > this->height()) return;

	auto pixel_pos = this->widget_to_image(pos);

	if (not this->is_pixel_in_document(pixel_pos))
	{
		if (not this->is_drawing_outside_canvas_) // just began drawing outside
		{
			this->is_drawing_outside_canvas_ = true;

			pixel_pos.setX(std::clamp(pixel_pos.x(),0, static_cast<int>(this->document_->width()) - 1));
			pixel_pos.setY(std::clamp(pixel_pos.y(), 0, static_cast<int>(this->document_->height()) - 1));

			emit this->tool_action_update(pixel_pos, false);

			this->update_texture();
		}
		else return;
	}
	else
	{
		if (this->is_drawing_outside_canvas_) // just began drawing inside
		{
			this->is_drawing_outside_canvas_ = false;

			emit this->tool_action_update(pixel_pos, true);

			this->update_texture();
		}
		else
		{
			emit this->tool_action_update(pixel_pos, false);

			this->update_texture();
		}
	}
}

void
canvas_view_t::update_texture()
{
	if (canvas_texture_ != 0) glDeleteTextures(1, &canvas_texture_);

	auto pixels = document_->composite_pixels(false, true);
	if (pixels.empty())
	{
		canvas_texture_ = 0;
		return;
	}

	glGenTextures(1, &canvas_texture_);
	glBindTexture(GL_TEXTURE_2D, canvas_texture_);

	glTexImage2D(GL_TEXTURE_2D,
	             0,
	             GL_RGBA,
	             static_cast<GLsizei>(document_->width()),
	             static_cast<GLsizei>(document_->height()),
	             0,
	             GL_RGBA,
	             GL_UNSIGNED_BYTE,
	             pixels.data());

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	update();
}

QPoint
canvas_view_t::widget_to_world(const QPoint &screen) const
{
	const auto clamped_screen  = QPoint(std::clamp(screen.x(), 0, this->width()), std::clamp(screen.y(), 0, this->height()));

	const auto aspect = static_cast<float>(this->width()) / static_cast<float>(this->height());

	const auto visible_world_width = zoom_ * aspect;
	const auto visible_world_height = zoom_;
	
	const auto screen_center_x = this->width() / 2;
	const auto screen_center_y = this->height() / 2;

	const auto world_x = (clamped_screen.x() - screen_center_x) * (visible_world_width / width()) - pan_offset_.x();
	const auto world_y = (screen_center_y - clamped_screen.y()) * (visible_world_height / height()) + pan_offset_.y();
	
	return QPoint{static_cast<int>(world_x), static_cast<int>(world_y)};
}

bool
canvas_view_t::is_pixel_in_document(const QPoint &pixel) const
{
	const auto doc_width = static_cast<float>(this->document_->width());
	const auto doc_height = static_cast<float>(this->document_->height());

	if (pixel.x() < 0 or pixel.x() > doc_width or
	    pixel.y() < 0 or pixel.y() > doc_height)
	{
		return false;
	}

	return true;
}

QPoint
canvas_view_t::widget_to_image(const QPoint &screen) const
{
	const auto world  = this->widget_to_world(screen);

	const auto doc_width = static_cast<float>(this->document_->width());
	const auto doc_height = static_cast<float>(this->document_->height());

	auto pixel_x = world.x() + doc_width / 2.0f;
	auto pixel_y = doc_height / 2.0f - world.y();

	return QPoint{static_cast<int>(pixel_x), static_cast<int>(pixel_y)};
}

void
canvas_view_t::on_refresh_preview()
{
	this->update_texture();
}

void
canvas_view_t::on_new_outline_data(const QImage mask)
{
	if (outline_texture_ != 0) glDeleteTextures(1, &outline_texture_);

	glGenTextures(1, &outline_texture_);
	glBindTexture(GL_TEXTURE_2D, outline_texture_);
	glTexImage2D(GL_TEXTURE_2D,
		0,
		GL_RGBA,
		mask.width(),
		mask.height(),
		0,
		GL_RGBA,
		GL_UNSIGNED_BYTE,
		mask.bits());
	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	outline_scale_ = mask.size();

	update();
}

void
canvas_view_t::wheelEvent(QWheelEvent *event)
{
	constexpr float zoom_speed = 10.0f;
	constexpr float zoom_min = 10.0f;

	const float zoom_max = document_->height() * 2;

	const double pan_limit_x = document_->width() * 2;
	const double pan_limit_y = document_->height() * 2;

	const float delta = static_cast<float>(event->angleDelta().y());

	if ((event->modifiers() & Qt::ControlModifier) or
	    (event->modifiers() & Qt::MetaModifier))
	{
		auto cursor_pos = event->position().toPoint();
		
		auto world_before = widget_to_world(cursor_pos); // Helper function, or copy logic

		if (delta < 0.0f && this->zoom_ < zoom_max) this->zoom_ += zoom_speed;
		else if (delta > 0.0f && this->zoom_ > zoom_min) this->zoom_ -= zoom_speed;

		auto world_after = widget_to_world(cursor_pos);
		this->pan_offset_ += -world_before - -world_after;
	}
	else if (event->modifiers() & Qt::ShiftModifier)
	{
		int base = (delta > 0) ? 1 : (delta < 0) ? -1 : 0;
		
		this->pan_offset_.rx() += base * zoom_ / 10;
	}
	else
	{
		int base = (delta > 0) ? 1 : (delta < 0) ? -1 : 0;

		this->pan_offset_.ry() -= base * zoom_ / 10;
	}

	{
		this->pan_offset_.rx() = std::clamp(this->pan_offset_.x(),
							-pan_limit_x,
							pan_limit_x);

		this->pan_offset_.ry() = std::clamp(this->pan_offset_.y(),
							-pan_limit_y,
							pan_limit_y);
	}

	update();
}

} // namespace sprite_maker
