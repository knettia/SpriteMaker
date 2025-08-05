#include "panels/tool_options_panel.hpp"
// #include "qdebug.h"

#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QDrag>
#include <QMimeData>

namespace sprite_maker
{

tool_options_panel_t::tool_options_panel_t(QWidget *parent)
:
	QWidget(parent),
	current_options(nullptr)
{
	this->layout_ = new QVBoxLayout(this);

	this->setLayout(this->layout_);
}

void
tool_options_panel_t::on_new_options(QWidget *options)
{
	if (this->current_options)
	{
		this->layout_->removeWidget(this->current_options);
		this->current_options->setParent(nullptr);
	}

	// qDebug() << options;

	this->layout_->addWidget(options);
	options->setParent(this);

	this->current_options = options;
}

} // namespace sprite_maker
