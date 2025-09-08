#include "Global/MenuWidget/ApplicationInfoWidget.hpp"

/*!
 * \class ApplicationInfoWidget
 * \brief The ApplicationInfoWidget class represents a widget that displays application information.
 *
 * The ApplicationInfoWidget class is a custom widget that shows application information using a
 * QWebEngineView to render a web page. It is typically used in the menu section of the application
 * to provide introductory information or help content.
 */

/*!
 * Constructs an ApplicationInfoWidget object with the given \p parent.
 *
 * \param parent The parent widget.
 */
ApplicationInfoWidget::ApplicationInfoWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *mainLayout(new QVBoxLayout(this));

    QWebEngineView *introductionWebsite(new QWebEngineView(this));
    introductionWebsite->load(QUrl(QStringLiteral("qrc:/resources/presentation.xhtml")));
    mainLayout->addWidget(introductionWebsite);

    setLayout(mainLayout);
}
