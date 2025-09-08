#include "EditMenu/ElementBlock/AbstractElementBlock.hpp"

#include "Global/ElementIDGenerator.hpp"

AbstractElementBlock::AbstractElementBlock(QString const& elementDescription, ElementCanvas *elementCanvas, QWidget *parent)
    : QFrame(parent)
    , _elementCanvas(elementCanvas)
    , _layout(new QHBoxLayout(this))
    , _elementDescription(elementDescription)
    , _elementID(ElementIDGenerator::instance().generateUniqueID())
{
    QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    setSizePolicy(sizePolicy);
    setLayout(_layout);
//    setMinimumHeight(10);
    setMaximumHeight(100);
    setMinimumSize(size());
}

QString AbstractElementBlock::elementDescription() const
{
    return _elementDescription;
}

QString AbstractElementBlock::elementStyle() const
{
    return _elementStyle;
}

void AbstractElementBlock::deleteElementID()
{
    ElementIDGenerator::instance().deleteID(_elementID);
}

void AbstractElementBlock::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit pressed();
    }

    QFrame::mousePressEvent(event);
}

bool AbstractElementBlock::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == (QEvent::MouseButtonPress | QEvent::MouseButtonDblClick | QEvent::InputMethodQuery)) {
        emit pressed();
    }

    return QFrame::eventFilter(obj, event);
}
