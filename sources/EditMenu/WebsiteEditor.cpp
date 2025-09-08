#include "EditMenu/WebsiteEditor.hpp"

#include "EditMenu/CustomToolTip.hpp"
#include "EditMenu/ElementCanvas.hpp"
#include "EditMenu/ElementBlock/BorderWidget.hpp"
#include "EditMenu/ElementBlock/ElementBlock.hpp"
#include "EditMenu/WebPage.hpp"

#include "MainWindow.hpp"

/*!
 * \class WebsiteEditor
 * \brief The WebsiteEditor class represents the website editing menu in the application.
 *
 * The WebsiteEditor class provides functionalities for editing a website project. It allows the user to
 * switch between a web view and an editing view, display tooltips, and manage the project path.
 */

/*!
 * Constructs a WebsiteEditor object with the given \p projectPath and \p parent.
 *
 * \param projectPath The path of the project to be loaded.
 * \param parent      The parent widget.
 */
WebsiteEditor::WebsiteEditor(QString const& projectPath, MainWindow *mainWindow)
    : QWidget(mainWindow)
    , _stackedLayout(new QStackedLayout(this))
    , _customToolTip(nullptr)
    , _elementCanvas(new ElementCanvas(QDir(projectPath).dirName(), this))
    , _webPage(new WebPage(this))
    , _mainWindow(mainWindow)
    , _projectPath(projectPath)
{
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(_elementCanvas);
    _stackedLayout->addWidget(scrollArea);

    // load projectpath instead
//    _webPage->load(QUrl(QStringLiteral("qrc:/resources/test.xhtml")));
    _stackedLayout->addWidget(_webPage);

    loadWebPage();
    setLayout(_stackedLayout);
}

ElementCanvas* WebsiteEditor::elementCanvas() const
{
    return _elementCanvas;
}

MainWindow* WebsiteEditor::mainWindow() const
{
    return _mainWindow;
}

/*!
 * Toggles between the web view and the editing view in the WebsiteEditor.
 */
void WebsiteEditor::toggleView()
{
    int currentIndex(_stackedLayout->currentIndex());
    int newIndex(currentIndex == 0 ? 1 : 0);

    if (newIndex == 1) {
        _webPage->reload();
        seeWebPage();
    }
    _stackedLayout->setCurrentIndex(newIndex);
}

/*!
 * Displays a tooltip with the specified \p toolTipText at the current cursor position.
 *
 * \param toolTipText The text to be displayed in the tooltip.
 */
void WebsiteEditor::displayToolTip(QString const& toolTipText)
{
    if (!_customToolTip) {
        _customToolTip = new CustomToolTip(toolTipText, this);
    }

    QPoint toolTipPos(mapToGlobal(QPoint(0, 0)));
    _customToolTip->adjustSize();
    _customToolTip->move(toolTipPos);
    _customToolTip->show();
}

/*!
 * Hides the currently displayed tooltip.
 */
void WebsiteEditor::hideToolTip()
{
    if (_customToolTip) {
        _customToolTip->close();
        _customToolTip = nullptr;
    }
}

void WebsiteEditor::seeWebPage()
{
    QStringList htmlCode;
    if (_elementCanvas->canvasHtmlCode().size() != 7)
    {
        htmlCode = _elementCanvas->canvasHtmlCodeWithStyle();
    }

    _webPage->setHtml(htmlCode.join(""));
}

void WebsiteEditor::newWebPage()
{
    clearElementCanvas(_elementCanvas->layout());
}

void WebsiteEditor::loadWebPage()
{
    clearElementCanvas(_elementCanvas->layout());
    QString fileName(_projectPath + "/index.xhtml");
    QFile inputFile(fileName);
    if (inputFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QXmlStreamReader xml(&inputFile);
        int startLine = 8;
        int currentLine = 0;
        while (!xml.atEnd() && !xml.hasError())
        {
            QXmlStreamReader::TokenType token = xml.readNext();
            if (token == QXmlStreamReader::StartElement)
            {
                currentLine = xml.lineNumber();
                if (currentLine > startLine)
                {
                    QString tagName = xml.name().toString();
                    QString elementText = "";
                    if (tagName == "label")
                    {
                        elementText = xml.readElementText();
                        xml.readNext();
                        tagName = xml.attributes().value("type").toString();
                        xml.skipCurrentElement();
                        xml.readNext();
                    }
//                    else if (tagName == "div")
//                    {
//                        xml.readNext();
//                        xml.readNext();
//                        xml.readNext();
//                    }
                    else {
                        if (tagName == "input")
                        {
                            tagName = xml.attributes().value("type").toString();
                        }
                        else if (tagName == "table")
                        {
                            tagName = xml.name().toString();
                            QString size;
                            int nRows = 0;
                            int nCols = 0;
                            while (!xml.isEndElement() || xml.name().toString() != "table")
                            {
                                xml.readNext();
                                if (xml.isStartElement() && xml.name().toString() == "tr") nRows++;
                                if (xml.isStartElement() && xml.name().toString() == "th") nCols++;
                                if (xml.isCharacters())
                                {
                                    elementText += xml.text() + ";";
                                }
                            }
                            size = QString::number(nRows) + "," + QString::number(nCols) + ";";
                            elementText = size + elementText;
                        }
                    }
                    if (!tagName.isEmpty() && tagName != "br") {
//                        qDebug() << tagName << "et" << elementText;
                        _elementCanvas->addElementBlock(tagName, "", elementText);
                    }
                }
            }
        }
    }
    inputFile.close();
    seeWebPage();
}

void WebsiteEditor::saveWebPage(QString const& path)
{
    QString projectPath(path == "" ? _projectPath : path);
    QStringList htmlCode(_elementCanvas->canvasHtmlCodeWithStyle());
    htmlCode.append("</body>");
    htmlCode.append("</html>");

    // utiliser QDir pour y mettre images etc (la template doit déjà y etre
    QString fileName(projectPath + "/index.xhtml");
    QFile outputFile(fileName);
    if (outputFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream edit(&outputFile);
        for (auto const& line : htmlCode) edit << line << Qt::endl;
    }
    outputFile.close();
}

void WebsiteEditor::clearElementCanvas ( QLayout *layout )
{
    QLayoutItem* child;
    while ( layout->count() != 0 ) {
        child = layout->takeAt ( 0 );
        if ( child->layout() != 0 ) {
            clearElementCanvas ( child->layout() );
        } else if ( child->widget() != 0 ) {
            delete child->widget();
        }

        delete child;
    }
}
