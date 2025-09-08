#include "EditMenu/ElementBlock/ElementBlockGroup.hpp"

#include "EditMenu/ElementBlock/BorderWidgetWithElementBlock.hpp"
#include "EditMenu/ElementBlock/BorderWidget.hpp"
#include "EditMenu/ElementCanvas.hpp"

ElementBlockGroup::ElementBlockGroup(QString const& elementDescription, ElementCanvas *elementCanvas, QWidget *parent)
    : AbstractElementBlock(elementDescription, elementCanvas, parent)
{
    setMaximumHeight(200);
    _elementStyle = "display: flex;";
    addElementBlock("Paragraph", "ahahah");
    addElementBlock("Paragraph", "ohooh");
}

void ElementBlockGroup::addElementBlock(QString const& elementName, QString const& elementDescription, QString const& elementText)
{
    BorderWidgetWithElementBlock *borderWidgetWithElementBlock(new BorderWidgetWithElementBlock(elementName, elementDescription, elementText, _elementCanvas, true, this));
    borderWidgetWithElementBlock->abstractElementBlock()->updateStyle("flex: 1;");
    connect(borderWidgetWithElementBlock->abstractElementBlock(), &AbstractElementBlock::pressed, [this]() {
        emit pressed();
    });
    _layout->addWidget(borderWidgetWithElementBlock);
    _borderWidgetWithElementBlockVector.append(borderWidgetWithElementBlock);
}

void ElementBlockGroup::hideElementBlock()
{
    for (auto& borderWidgetWithElementBlock : _borderWidgetWithElementBlockVector) {
        borderWidgetWithElementBlock->borderWidget()->setVisible(false);
    }
}

void ElementBlockGroup::changeSelectedElementStyle(QString const& style)
{
    _borderWidgetWithElementBlockVector.at(selectedBorderWidgetWithElementBlockIndex)->abstractElementBlock()->updateStyle(style);
}

void ElementBlockGroup::elementSelected(BorderWidgetWithElementBlock *borderWidgetWithElementBlockSelected)
{
    selectedBorderWidgetWithElementBlockIndex = _borderWidgetWithElementBlockVector.indexOf(borderWidgetWithElementBlockSelected);
    bool isSelected;

    for (auto& borderWidgetWithElementBlock : _borderWidgetWithElementBlockVector) {
        isSelected = borderWidgetWithElementBlock == borderWidgetWithElementBlockSelected;
        borderWidgetWithElementBlock->borderWidget()->setVisible(isSelected);
    }
}

void ElementBlockGroup::changeElementIndex(BorderWidgetWithElementBlock *borderWidgetWithElementBlock, bool haveToGoUp)
{
    int currentIndex(_layout->indexOf(borderWidgetWithElementBlock));
    int lastIndex(_layout->count() - 1);
    int newIndex(currentIndex + (haveToGoUp ? -1 : 1));

    if (haveToGoUp && currentIndex > 0) {
        _layout->takeAt(currentIndex);
        _layout->insertWidget(newIndex, borderWidgetWithElementBlock);
        _borderWidgetWithElementBlockVector.swapItemsAt(currentIndex, newIndex);
    } else if (!haveToGoUp && currentIndex >= 0 && currentIndex < lastIndex) {
        _layout->takeAt(currentIndex);
        _layout->insertWidget(newIndex, borderWidgetWithElementBlock);
        _borderWidgetWithElementBlockVector.swapItemsAt(currentIndex, newIndex);
    }
}

void ElementBlockGroup::removeElement(BorderWidgetWithElementBlock *borderWidgetWithElementBlock)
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

QStringList ElementBlockGroup::generateHTMLCode() const
{
    QString elementStyle(_elementStyle == "" ? "" : " style=\"" + _elementStyle + "\"");
    QStringList list;
    list.append("<div" + elementStyle + " id=\"" + _elementID + "\">");

    for (auto const* borderWidgetWithElementBlock : _borderWidgetWithElementBlockVector) {
        list.append(borderWidgetWithElementBlock->abstractElementBlock()->generateHTMLCode());
    }

    list.append("</div>");
    return list;
}

void ElementBlockGroup::updateStyle(QString const& style)
{
    _elementStyle = style;
}
