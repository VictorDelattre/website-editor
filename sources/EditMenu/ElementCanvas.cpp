#include "EditMenu/ElementCanvas.hpp"

#include "EditMenu/ElementBlock/BorderWidget.hpp"
#include "EditMenu/ElementBlock/BorderWidgetWithElementBlock.hpp"
#include "EditMenu/ElementBlock/ElementBlock.hpp"

ElementCanvas::ElementCanvas(QString const& projectName, QWidget *parent)
    : QFrame(parent)
    , _layout(new QVBoxLayout(this))
    , _projectName(projectName)
{
    initMap();

    _layout->setAlignment(Qt::AlignTop);
    setLayout(_layout);
}

void ElementCanvas::changeSelectedElementStyle(QString const& style)
{
    _borderWidgetWithElementBlockVector.at(selectedBorderWidgetWithElementBlockIndex)->abstractElementBlock()->updateStyle(style);
}

void ElementCanvas::addElementBlock(QString const& elementName, QString const& elementDescription, QString const& elementText)
{
    BorderWidgetWithElementBlock *borderWidgetWithElementBlock(new BorderWidgetWithElementBlock(elementName, elementDescription, elementText, this, false, this));
    _layout->addWidget(borderWidgetWithElementBlock);
    _borderWidgetWithElementBlockVector.append(borderWidgetWithElementBlock);
}

void ElementCanvas::elementSelected(BorderWidgetWithElementBlock *borderWidgetWithElementBlockSelected)
{
    selectedBorderWidgetWithElementBlockIndex = _borderWidgetWithElementBlockVector.indexOf(borderWidgetWithElementBlockSelected);
    bool isSelected;

    for (auto& borderWidgetWithElementBlock : _borderWidgetWithElementBlockVector) {
        isSelected = borderWidgetWithElementBlock == borderWidgetWithElementBlockSelected;
        borderWidgetWithElementBlock->borderWidget()->setVisible(isSelected);
    }
}

void ElementCanvas::changeElementIndex(BorderWidgetWithElementBlock *borderWidgetWithElementBlock, bool haveToGoUp)
{
    int currentIndex(_layout->indexOf(borderWidgetWithElementBlock));
    int lastIndex(_layout->count() - 1);
    int newIndex(currentIndex + (haveToGoUp ? -1 : 1));

    if (haveToGoUp && currentIndex > 0) {
        _layout->takeAt(currentIndex);
        _layout->insertWidget(newIndex, borderWidgetWithElementBlock);
        _borderWidgetWithElementBlockVector.swapItemsAt(currentIndex, newIndex);
//        elementSelected(borderWidgetWithElementBlock);
    } else if (!haveToGoUp && currentIndex >= 0 && currentIndex < lastIndex) {
        _layout->takeAt(currentIndex);
        _layout->insertWidget(newIndex, borderWidgetWithElementBlock);
        _borderWidgetWithElementBlockVector.swapItemsAt(currentIndex, newIndex);
//        elementSelected(borderWidgetWithElementBlock);
    }
}

void ElementCanvas::removeElement(BorderWidgetWithElementBlock *borderWidgetWithElementBlock)
{
    auto it = std::find_if(_borderWidgetWithElementBlockVector.begin(), _borderWidgetWithElementBlockVector.end(),
                           [borderWidgetWithElementBlock](auto const& element) {
                               return element == borderWidgetWithElementBlock;
                           });

    if (it != _borderWidgetWithElementBlockVector.end()) {
        _borderWidgetWithElementBlockVector.erase(it);
        borderWidgetWithElementBlock->abstractElementBlock()->deleteElementID();
        borderWidgetWithElementBlock->deleteLater();
    }
}

QStringList ElementCanvas::canvasHtmlCodeWithStyle() const
{
    // add style.css
    QString cssCode(R"(
    /* Classic warm */

    /* Reset */
    html, body, div, span, applet, object, iframe,
    h1, h2, h3, h4, h5, h6, p, blockquote, pre,
    a, abbr, acronym, address, big, cite, code,
    del, dfn, em, img, ins, kbd, q, s, samp,
    small, strike, strong, sub, sup, tt, var,
    b, u, i, center,
    dl, dt, dd, ol, ul, li,
    fieldset, form, label, legend,
    table, caption, tbody, tfoot, thead, tr, th, td {
      margin: 0;
      padding: 0;
      border: 0;
      outline: 0;
      font-size: 100%;
      vertical-align: baseline;
      background: transparent;
    }

    /* Global Styles */
    body {
      font-family: Arial, sans-serif;
      font-size: 16px;
      line-height: 1.5;
      color: #333;
      background-color: #FCE2C4; /* Soft peach background */
    }

    .container {
      max-width: 1200px;
      margin: 0 auto;
      padding: 20px;
    }

    /* Header Styles */
    header {
      background-color: #FFB997; /* Coral header */
      padding: 20px;
      text-align: center;
      box-shadow: 0 2px 5px rgba(0, 0, 0, 0.1); /* Box shadow */
    }

    header h1 {
      color: #FFF;
      font-size: 32px;
      font-weight: bold;
      text-shadow: 2px 2px 4px rgba(0, 0, 0, 0.3); /* Text shadow */
    }

    /* Navigation Styles */
    nav {
      margin-top: 20px;
      text-align: center;
    }

    nav ul {
      list-style-type: none;
      margin: 0;
      padding: 0;
    }

    nav ul li {
      display: inline-block;
      margin-right: 10px;
    }

    nav ul li a {
      text-decoration: none;
      color: #555;
      padding: 8px 16px;
      border-radius: 4px;
      transition: background-color 0.3s ease;
    }

    nav ul li a:hover {
      background-color: #FFDAB3; /* Hover background color */
    }

    /* Main Content Styles */
    main {
      margin-top: 20px;
      background-color: #FFF;
      padding: 20px;
      border-radius: 4px;
      box-shadow: 0 2px 5px rgba(0, 0, 0, 0.1); /* Box shadow */
    }

    main h2 {
      color: #FFB997; /* Coral heading */
      margin-bottom: 10px;
    }

    main p {
      margin-bottom: 15px;
    }

    main a {
      color: #FF7F50; /* Salmon link color */
    }

    /* Footer Styles */
    footer {
      background-color: #FFB997; /* Coral footer */
      padding: 20px;
      text-align: center;
      color: #FFF;
    }

    /* Responsive Styles */
    @media (max-width: 768px) {
      .container {
        padding: 10px;
      }

      header, footer {
        padding: 10px;
      }
    }
    )");
    QStringList canvasHtmlCode;
    canvasHtmlCode.append("<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.0 Strict//EN\"");
    canvasHtmlCode.append("\"http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd\">");
    canvasHtmlCode.append("<html xmlns=\"http://www.w3.org/1999/xhtml\" xml:lang=\"en\" lang=\"en\">");
    canvasHtmlCode.append("<head>");
    canvasHtmlCode.append("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=utf-8\"/>");
//            << "        <link rel=\"stylesheet\" type=\"text/css\" href=\"css/" + templateName + ".css\" />\n"
    canvasHtmlCode.append("<style>" + cssCode + "</style>");
    canvasHtmlCode.append("<title>" + _projectName + "</title>");
    canvasHtmlCode.append("</head>");
    canvasHtmlCode.append("<body>");
    canvasHtmlCode.append("<header>");
    canvasHtmlCode.append("</header>");
    canvasHtmlCode.append("<main>");

    for (auto const& borderWidgetWithElementBlock : _borderWidgetWithElementBlockVector) {
        canvasHtmlCode.append(borderWidgetWithElementBlock->abstractElementBlock()->generateHTMLCode());
        canvasHtmlCode.append("<br />");
    }

    canvasHtmlCode.append("</main>");
    canvasHtmlCode.append("<footer>");
    canvasHtmlCode.append("</footer>");

    return canvasHtmlCode;
}

QStringList ElementCanvas::canvasHtmlCode() const
{
    // add style.css
    QStringList canvasHtmlCode;
    canvasHtmlCode.append("<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.0 Strict//EN\"");
    canvasHtmlCode.append("\"http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd\">");
    canvasHtmlCode.append("<html xmlns=\"http://www.w3.org/1999/xhtml\" xml:lang=\"en\" lang=\"en\">");
    canvasHtmlCode.append("<head>");
    canvasHtmlCode.append("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=utf-8\"/>");
    canvasHtmlCode.append("<title>" + _projectName + "</title>");
    canvasHtmlCode.append("</head>");
    canvasHtmlCode.append("<body>");

    for (auto const& borderWidgetWithElementBlock : _borderWidgetWithElementBlockVector) {
        canvasHtmlCode.append(borderWidgetWithElementBlock->abstractElementBlock()->generateHTMLCode());
        canvasHtmlCode.append("<br />");
    }

    return canvasHtmlCode;
}

ElementType ElementCanvas::textToElementType(QString const& text) const
{
    if (_textToElementTypeMap.contains(text)) {
        return _textToElementTypeMap[text];
    }

    return ElementType::NONE;
}

void ElementCanvas::initMap()
{
    _textToElementTypeMap["Paragraph"] = ElementType::PARAGRAPH;
    _textToElementTypeMap["p"] = ElementType::PARAGRAPH;

    _textToElementTypeMap["Title"] = ElementType::TITLE;
    _textToElementTypeMap["h1"] = ElementType::TITLE;
    _textToElementTypeMap["h2"] = ElementType::TITLE;
    _textToElementTypeMap["h3"] = ElementType::TITLE;
    _textToElementTypeMap["h4"] = ElementType::TITLE;
    _textToElementTypeMap["h5"] = ElementType::TITLE;

    _textToElementTypeMap["Table"] = ElementType::TABLE;
    _textToElementTypeMap["table"] = ElementType::TABLE;

    _textToElementTypeMap["Text"] = ElementType::INPUT;
    _textToElementTypeMap["text"] = ElementType::INPUT;

    _textToElementTypeMap["Group"] = ElementType::GROUP;
    _textToElementTypeMap["div"] = ElementType::GROUP;

    _textToElementTypeMap["Image"] = ElementType::IMAGE;
    _textToElementTypeMap["Audio"] = ElementType::AUDIO;
    //...
}
