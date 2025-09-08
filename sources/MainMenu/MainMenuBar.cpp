#include "MainMenu/MainMenuBar.hpp"

#include "MainWindow.hpp"

/*!
 * \class MainMenuBar
 * \brief The MainMenuBar class represents the main menu bar of the application.
 *
 * The MainMenuBar class provides a menu bar with various actions for the main window
 * of the application. It contains options for creating new projects, loading existing
 * projects, accessing settings, and quitting the application.
 */

/*!
 * Constructs a MainMenuBar object with the given \p mainWindow as the parent.
 *
 * \param mainWindow A pointer to the MainWindow object that owns the menu bar.
 */
MainMenuBar::MainMenuBar(MainWindow *mainWindow)
    : CustomMenuBar(mainWindow)
    , _mainWindow(mainWindow)
{
    QMenu *menu(nullptr);
    QAction *action(nullptr);

    menu = addMenu(tr("&File"));

    // New Project action
    action = menu->addAction(tr("New Project"), _mainWindow, &MainWindow::newProject);
    action->setShortcut(Qt::CTRL + Qt::Key_N);

    // Load Project action
    action = menu->addAction(tr("Load Project"), _mainWindow, &MainWindow::loadProject);
    action->setShortcut(Qt::CTRL + Qt::Key_L);

    menu->addSeparator();

    // Settings action
    action = menu->addAction(tr("&Settings"), _mainWindow, &MainWindow::settings);
    action->setShortcut(Qt::CTRL + Qt::Key_T);

    // Quit action
    action = menu->addAction(tr("&Quit"), _mainWindow, &MainWindow::close);
    action->setShortcut(Qt::CTRL + Qt::Key_Q);
}
