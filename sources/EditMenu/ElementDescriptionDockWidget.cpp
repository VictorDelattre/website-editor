#include "EditMenu/ElementDescriptionDockWidget.hpp"

/*!
 * \class ElementDescriptionDockWidget
 * \brief The ElementDescriptionDockWidget class represents a dock widget for element descriptions.
 *
 * The ElementDescriptionDockWidget class provides a dock widget that displays descriptions for
 * elements. It is used in the editing menu of the application to allow users to view and edit
 * the descriptions of elements.
 */

/*!
 * Constructs an ElementDescriptionDockWidget object with the given \p text and \p parent.
 *
 * \param text   The text to be displayed in the dock widget.
 * \param parent The parent widget.
 */
ElementDescriptionDockWidget::ElementDescriptionDockWidget(QString const& text, QWidget *parent)
    : QDockWidget(tr("Description"), parent)
    , _label(new QLabel(text, this))
{
    setWidget(_label);
    setMinimumSize(_label->sizeHint());
    // set fixed size
//    setSizePolicy(Qt);
    setAllowedAreas(Qt::RightDockWidgetArea);
}

void ElementDescriptionDockWidget::updateText(QString const& description)
{
    _label->setText(description);
}
