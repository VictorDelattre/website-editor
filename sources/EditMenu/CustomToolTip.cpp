#include "EditMenu/CustomToolTip.hpp"

/*!
 * \class CustomToolTip
 * \brief The CustomToolTip class represents a custom tooltip widget.
 *
 * The CustomToolTip class is a QLabel-based widget that displays a custom tooltip with the specified text. It is used
 * to provide additional information or context to the user when they hover over certain elements in the application.
 * The tooltip widget has a rounded border, a light gray background color, and yellow text color. It is transparent for
 * mouse events and is shown without activating the main window. The tooltip is automatically deleted when closed.
 */

/*!
 * Constructs a CustomToolTip object with the given \p text and \p parent widget.
 *
 * \param text   The text to be displayed in the tooltip.
 * \param parent The parent widget.
 */
CustomToolTip::CustomToolTip(QString const& text, QWidget *parent)
    : QLabel(text, parent, Qt::ToolTip | Qt::Window)
{
    setStyleSheet("QLabel {"
                  "border-radius: 10px;"
                  "background-color: white;"
                  "color: black;"
                  "}");

    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_DeleteOnClose);
    setAlignment(Qt::AlignLeft);

    setWordWrap(true);
    setMargin(5);
}
