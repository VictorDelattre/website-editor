#include "EditMenu/Expander.hpp"

/*!
 * \class Expander
 * \brief The Expander class represents a button that expands and collapses a tree widget item.
 *
 * The Expander class is used to create a button that can expand and collapse a tree widget item.
 * It provides functionality for adding widgets to the expanded view and rotating the icon based
 * on the expanded or collapsed state.
 */

/*!
 * Constructs an Expander object with the given \p text, \p maxCol, and \p treeWidget.
 *
 * \param text       The text to be displayed on the button.
 * \param maxCol     The maximum number of columns for the expanded view.
 * \param treeWidget The tree widget to which the Expander button belongs.
 */
Expander::Expander(QString const& text, uint maxCol, QTreeWidget *treeWidget)
    : QPushButton(text, treeWidget)
    , _treeWidgetItem(new QTreeWidgetItem(treeWidget))
    , _frameLayout(nullptr)
    , _normalIcon(":/resources/icons/Button/right-arrow.png")
    , _rotatedIcon(":/resources/icons/Button/down-arrow.png")
    , _maxCol(maxCol)
{
    setIcon(_normalIcon);

    treeWidget->setItemWidget(_treeWidgetItem, 0, this);

    QFrame *frame(new QFrame(treeWidget));
    _frameLayout = new QGridLayout(frame);
    _frameLayout->setContentsMargins(0, 11, 0, 11);

    QTreeWidgetItem *container(new QTreeWidgetItem(_treeWidgetItem));
    container->setDisabled(true);
    treeWidget->setItemWidget(container, 0, frame);

    connect(this, &QPushButton::pressed, this, &Expander::onPressed);
    connect(this, &QPushButton::pressed, this, &Expander::rotateIcon);
}

/*!
 * Constructs an Expander object with the given \p text, \p maxCol, \p treeWidgetItem, and \p treeWidget.
 *
 * \param text           The text to be displayed on the button.
 * \param maxCol         The maximum number of columns for the expanded view.
 * \param treeWidgetItem The tree widget item to which the Expander button belongs.
 * \param treeWidget     The tree widget to which the Expander button and item belong.
 */
Expander::Expander(QString const& text, uint maxCol, QTreeWidgetItem *treeWidgetItem, QTreeWidget *treeWidget)
    : QPushButton(text, treeWidget)
    , _treeWidgetItem(new QTreeWidgetItem(treeWidgetItem))
    , _frameLayout(nullptr)
    , _normalIcon(":/resources/icons/Button/right-arrow.png")
    , _rotatedIcon(":/resources/icons/Button/down-arrow.png")
    , _maxCol(maxCol)
{
    setIcon(_normalIcon);

    treeWidget->setItemWidget(_treeWidgetItem, 0, this);

    QFrame *frame(new QFrame(treeWidget));
    _frameLayout = new QGridLayout(frame);
    _frameLayout->setContentsMargins(0, 11, 0, 11);

    QTreeWidgetItem *container(new QTreeWidgetItem(_treeWidgetItem));
    container->setDisabled(true);
    treeWidget->setItemWidget(container, 0, frame);

    connect(this, &QPushButton::pressed, this, &Expander::onPressed);
    connect(this, &QPushButton::pressed, this, &Expander::rotateIcon);
}

/*!
 * Adds a widget to the expanded view of the Expander.
 *
 * \param widget The widget to be added to the expanded view.
 */
void Expander::addWidget(QWidget *widget)
{
    int count(_frameLayout->count());
    int row(count / _maxCol);
    int col(count % _maxCol);

    _frameLayout->addWidget(widget, row, col);
}

/*!
 * Handles the button press event by expanding or collapsing the associated tree widget item.
 */
void Expander::onPressed()
{
    _treeWidgetItem->setExpanded(!_treeWidgetItem->isExpanded());
}

/*!
 * Rotates the icon of the Expander based on the expanded or collapsed state.
 */
void Expander::rotateIcon()
{
    if (icon().cacheKey() == _normalIcon.cacheKey()) {
        setIcon(_rotatedIcon);
    } else {
        setIcon(_normalIcon);
    }
}
