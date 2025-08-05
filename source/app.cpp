#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QStyleFactory>

#include "panels/controls_panel.hpp"
#include "panels/layers_panel.hpp"

#include "tools/pencil.hpp"

#include "canvas/view.hpp"
#include "canvas/document.hpp"
#include "canvas/controller.hpp"
#include "panels/tool_options_panel.hpp"

int main(int argc, char *argv[])
{
	QApplication app(argc, argv);
	app.setStyle(QStyleFactory::create("Fusion"));

	QSurfaceFormat format;
	format.setVersion(4, 6);
	format.setProfile(QSurfaceFormat::CoreProfile);
	QSurfaceFormat::setDefaultFormat(format);

	QWidget	window;
	window.setWindowTitle("SpriteMaker");
	window.setMinimumSize(1250, 600);
	window.resize(1500, 800);

	auto splitter = new QSplitter(Qt::Horizontal, &window);

	auto work_area_widget = new QWidget(&window);
	auto work_area = new QVBoxLayout(work_area_widget);

	auto workspace_label = new QLabel("Workspace", &window);
	workspace_label->setAlignment(Qt::AlignCenter);

	work_area->addWidget(workspace_label, 0);

	auto document = std::make_shared<sprite_maker::canvas_document_t>(256, 256);

	auto controller = new sprite_maker::canvas_controller_t(&window, document);

	auto view = new sprite_maker::canvas_view_t(&window, document);

	QObject::connect(view,
	                 &sprite_maker::canvas_view_t::tool_action_begin,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_tool_action_begin);

	QObject::connect(view,
	                 &sprite_maker::canvas_view_t::tool_action_update,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_tool_action_update);

	QObject::connect(view,
	                 &sprite_maker::canvas_view_t::tool_action_end,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_tool_action_end);

	QObject::connect(view,
	                 &sprite_maker::canvas_view_t::undo_command,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_undo_command);

	QObject::connect(view,
	                 &sprite_maker::canvas_view_t::redo_command,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_redo_command);
	
	QObject::connect(controller,
	         &sprite_maker::canvas_controller_t::refresh_previews,
	         view,
	         &sprite_maker::canvas_view_t::on_refresh_preview);
	
	controller->set_view(view);

	view->setMinimumSize(500, 500);
	work_area->addWidget(view, 1);

	auto controls_panel = new sprite_maker::controls_panel_t(&window);

	QObject::connect(controls_panel,
	                 &sprite_maker::controls_panel_t::foreground_colour_changed,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_foreground_colour_changed);

	QObject::connect(controls_panel,
	                 &sprite_maker::controls_panel_t::background_colour_changed,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_background_colour_changed);

	QObject::connect(controls_panel,
	                 &sprite_maker::controls_panel_t::undo_command,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_undo_command);

	QObject::connect(controls_panel,
	                 &sprite_maker::controls_panel_t::redo_command,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_redo_command);

	work_area->addWidget(controls_panel, 0);

	splitter->addWidget(work_area_widget);

	auto side_splitter = new QSplitter(Qt::Vertical, &window);

	auto blueprint_widget = new QWidget(&window);
	auto blueprint_layout = new QVBoxLayout(&window);

	blueprint_widget->setLayout(blueprint_layout);

	auto blueprint_label = new QLabel("Blueprint", &window);
	blueprint_label->setAlignment(Qt::AlignCenter);
	blueprint_label->setMinimumWidth(250);
	blueprint_label->setMaximumWidth(500);
	blueprint_layout->addWidget(blueprint_label, 0);

	auto layers_panel = new sprite_maker::layers_panel_t(&window, document->layers());
	layers_panel->setMinimumWidth(250);
	layers_panel->setMaximumWidth(500);

	layers_panel->setMinimumHeight(250);
	// layers_panel->setMinimumHeight(250);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layer_added,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layer_added);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layer_deleted,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layer_deleted);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layer_renamed,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layer_renamed);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layer_moved,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layer_moved);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layers_selected,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layers_selected);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layer_visibility_changed,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layer_visibility_changed);

	QObject::connect(layers_panel,
	                 &sprite_maker::layers_panel_t::layer_activity_changed,
	                 controller,
	                 &sprite_maker::canvas_controller_t::on_layer_activity_changed);

	QObject::connect(controller,
	                 &sprite_maker::canvas_controller_t::create_new_layer,
	                 layers_panel,
	                 &sprite_maker::layers_panel_t::on_create_new_layer);

	QObject::connect(controller,
	                 &sprite_maker::canvas_controller_t::refresh_previews,
	                 layers_panel,
	                 &sprite_maker::layers_panel_t::on_refresh_previews);

	blueprint_layout->addWidget(layers_panel, 1);
	side_splitter->addWidget(blueprint_widget);
	side_splitter->setMinimumWidth(250);
	side_splitter->setMaximumWidth(500);

	auto toolkit_widget = new QWidget(&window);
	auto toolkit_layout = new QVBoxLayout(toolkit_widget);

	auto toolkit_label = new QLabel("Toolkit", &window);
	toolkit_label->setAlignment(Qt::AlignCenter);
	toolkit_label->setMinimumWidth(250);
	toolkit_label->setMaximumWidth(500);
	toolkit_layout->addWidget(toolkit_label, 0);

	auto tool_options = new sprite_maker::tool_options_panel_t(&window);

	tool_options->setMinimumWidth(250);
	tool_options->setMaximumWidth(500);

	tool_options->setMinimumHeight(250);

	QObject::connect(controller,
	                 &sprite_maker::canvas_controller_t::new_options,
	                 tool_options,
	                 &sprite_maker::tool_options_panel_t::on_new_options);
	
	toolkit_layout->addWidget(tool_options, 1);

	side_splitter->addWidget(toolkit_widget);

	side_splitter->setCollapsible(0, false);
	side_splitter->setCollapsible(1, false);

	splitter->addWidget(side_splitter);

	splitter->setCollapsible(0, false);
	splitter->setCollapsible(1, false);

	splitter->setSizes({600, 250});

	auto main_layout = new QHBoxLayout(&window);
	main_layout->addWidget(splitter);
	window.setLayout(main_layout);

	auto pencil = new sprite_maker::pencil_tool_t();

	controller->on_tool_selected(pencil);

	window.show();
	return app.exec();
}
