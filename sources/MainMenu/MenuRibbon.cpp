#include "MainMenu/MenuRibbon.hpp"

#include "MainMenu/MainMenuCentralWidget.hpp"
#include "MainWindow.hpp"

/*!
 * \class MenuRibbon
 * \brief The MenuRibbon class represents the menu ribbon in the main menu.
 *
 * The MenuRibbon class provides buttons for various actions in the main menu,
 * such as accessing information, creating a new project, loading a project,
 * configuring settings, and quitting the application.
 */

/*!
 * Constructs a MenuRibbon object with the given \p mainMenuCentralWidget, \p mainWindow, and \p parent.
 *
 * \param mainMenuCentralWidget The main menu central widget.
 * \param mainWindow            The main window.
 * \param parent                The parent widget.
 */
MenuRibbon::MenuRibbon(MainMenuCentralWidget *mainMenuCentralWidget, MainWindow *mainWindow, QWidget *parent)
    : QFrame(parent)
    , _mainMenuCentralWidget(mainMenuCentralWidget)
    , _mainWindow(mainWindow)
{
    QVBoxLayout *mainLayout(new QVBoxLayout(this));
    QPushButton *button(nullptr);

    button = new QPushButton(tr("Informations"), this);
    connect(button, &QPushButton::pressed, _mainMenuCentralWidget, &MainMenuCentralWidget::info);
    mainLayout->addWidget(button);

    button = new QPushButton(tr("New"), this);
    connect(button, &QPushButton::pressed, _mainMenuCentralWidget, &MainMenuCentralWidget::newProject);
    mainLayout->addWidget(button);

    button = new QPushButton(tr("Load"), this);
    connect(button, &QPushButton::pressed, _mainMenuCentralWidget, &MainMenuCentralWidget::loadProject);
    mainLayout->addWidget(button);

    mainLayout->addStretch();

    button = new QPushButton(tr("Settings"), this);
    connect(button, &QPushButton::pressed, _mainMenuCentralWidget, &MainMenuCentralWidget::settings);
    mainLayout->addWidget(button);

    button = new QPushButton(tr("Quit"), this);
    connect(button, &QPushButton::pressed, _mainWindow, &MainWindow::close);
    mainLayout->addWidget(button);

    setLayout(mainLayout);
}
