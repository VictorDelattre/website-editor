#include "Global/CustomMenuBar.hpp"

/*!
 * \class CustomMenuBar
 * \brief The CustomMenuBar class represents a customized menu bar widget.
 *
 * The CustomMenuBar class inherits from QMenuBar and provides additional functionality
 * for customization. It allows resetting the menu bar and clearing its contents.
 */

/*!
 * Constructs a CustomMenuBar object with the given \p parent.
 *
 * \param parent The parent widget.
 */
CustomMenuBar::CustomMenuBar(QWidget *parent)
    : QMenuBar(parent)
{

}

/*!
 * Resets the menu bar by clearing its contents and removing the corner widget, if present.
 * This restores the menu bar to its default state.
 */
void CustomMenuBar::reset()
{
    if (cornerWidget() != nullptr) {
        cornerWidget()->deleteLater();
        setCornerWidget(nullptr);
    }

    QMenuBar::clear();
}
