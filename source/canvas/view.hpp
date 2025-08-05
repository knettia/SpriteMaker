#pragma once

#include <memory>
#include <vector>
#include <cstdint>

#include <QOpenGLWidget>
#include <QApplication>
#include <QtOpenGL>

#include "canvas/document.hpp"
#include "core/tool.hpp"

#include <optional>

namespace sprite_maker
{

class canvas_view_t : public QOpenGLWidget, protected QOpenGLExtraFunctions
{
	Q_OBJECT
public:
	explicit canvas_view_t(QWidget *parent,
	                       std::shared_ptr<canvas_document_t> &document);

	~canvas_view_t() override;

	void
	update_texture();
protected:
	void
	initializeGL() override;

	void
	resizeGL(int width,
	         int height) override;

	void
	paintGL() override;

	void
	mousePressEvent(QMouseEvent *event) override;

	void
	mouseReleaseEvent(QMouseEvent *event) override;

	void
	mouseMoveEvent(QMouseEvent *event) override;

	void
	keyPressEvent(QKeyEvent *event) override;

	void
	wheelEvent(QWheelEvent *event) override;
private:
	[[nodiscard]]
	QPoint
	widget_to_world(const QPoint &widget_pos) const;

	[[nodiscard]]
	bool
	is_pixel_in_document(const QPoint &pixel) const;

	[[nodiscard]]
	QPoint
	widget_to_image(const QPoint &widget_pos) const;

	std::shared_ptr<canvas_document_t> document_;

	QGLShaderProgram *shader_program_ {};

	GLuint canvas_texture_ {};
	GLuint vao_ {};
	GLuint vbo_ {};
	GLuint ebo_ {};
	
	QElapsedTimer timer_;
	QTimer refresh_timer_;

	QGLShaderProgram *outline_shader_program_ {};
	GLuint outline_texture_ {};
	QSize outline_scale_ {};

	bool is_drawing_ = false;
	bool is_drawing_outside_canvas_ = false;
	QPoint last_mouse_pos_ {};

	float zoom_ = 250.0f;
	QPointF pan_offset_ { 0.0, 0.0 };
signals:
	void
	tool_action_begin(const sprite_maker::tool_action_kind_t kind,
	                  const QPoint image_pos);

	void
	tool_action_update(const QPoint image_pos, const bool should_reset);

	void
	tool_action_end();

	void
	undo_command();

	void
	redo_command();

	void
	outline_data_request(const QPoint position);
public slots:
	void
	on_refresh_preview();

	void
	on_new_outline_data(const QImage mask);
};

} // namespace sprite_maker
