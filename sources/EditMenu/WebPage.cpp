#include "EditMenu/WebPage.hpp"

/*!
 * \brief WebPage::WebPage
 * \param parent
 */
WebPage::WebPage(QWidget *parent)
    : QWebEngineView(parent)
{
    QWebEngineSettings::defaultSettings()->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, true);
    QWebEngineSettings::defaultSettings()->setAttribute(QWebEngineSettings::LocalContentCanAccessFileUrls, true);
}

