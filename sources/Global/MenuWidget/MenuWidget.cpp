#include "Global/MenuWidget/MenuWidget.hpp"

/*!
 * \class MenuWidget
 * \brief The MenuWidget class represents a custom menu widget.
 *
 * The MenuWidget class provides a custom menu widget that can be used in the application's
 * main view. It displays a title and a form layout for organizing menu items. The widget
 * is designed to be used within the MainWindow class.
 */

/*!
 * Constructs a MenuWidget object with the given \p title, \p mainWindow, and \p parent.
 *
 * \param title      The title of the menu widget.
 * \param mainWindow A pointer to the MainWindow object.
 * \param parent     The parent widget.
 */
MenuWidget::MenuWidget(QString const& title, MainWindow *mainWindow, QWidget *parent)
    : QWidget(parent)
    , _mainWindow(mainWindow)
    , _formLayout(new QFormLayout())
{
    QVBoxLayout *mainLayout(new QVBoxLayout(this));

    QLabel *titleLabel(new QLabel(title, this));
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    mainLayout->addStretch();
    mainLayout->addLayout(_formLayout);
    mainLayout->addStretch();

    setLayout(mainLayout);
}

/*!
 * Returns a pointer to the MainWindow object associated with the menu widget.
 *
 * \return A pointer to the MainWindow object.
 */
MainWindow* MenuWidget::mainWindow() const
{
    return _mainWindow;
}

/*!
 * Returns the form layout used by the menu widget.
 *
 * \return A pointer to the form layout.
 */
QFormLayout* MenuWidget::formLayout() const
{
    return _formLayout;
}
