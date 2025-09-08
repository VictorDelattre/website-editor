#include "EditMenu/EditMenuBar.hpp"

#include "EditMenu/WebsiteEditor.hpp"

#include "MainWindow.hpp"

/*!
 * \class EditMenuBar
 * \brief The EditMenuBar class represents the menu bar for the website editing menu.
 *
 * The EditMenuBar class provides menu options for performing actions related to the website editing menu,
 * such as creating a new project, loading a project, saving a project, exporting a project, configuring settings,
 * and quitting the application.
 */

/*!
 * Constructs an EditMenuBar object with the given \p websiteEditor and \p mainWindow.
 *
 * \param websiteEditor Pointer to the WebsiteEditor object.
 * \param mainWindow    Pointer to the MainWindow object.
 */
EditMenuBar::EditMenuBar(WebsiteEditor *websiteEditor, MainWindow *mainWindow)
    : CustomMenuBar(mainWindow)
    , _websiteEditor(websiteEditor)
    , _mainWindow(mainWindow)
{
    QCheckBox *previewCheckBox(new QCheckBox(tr("Preview HTML")));
    setCornerWidget(previewCheckBox);
    connect(previewCheckBox, &QCheckBox::clicked, _websiteEditor, &WebsiteEditor::toggleView);

    QMenu *menu(nullptr);
    QAction *action(nullptr);

    menu = addMenu(tr("&File"));

    // New Project action
    action = menu->addAction(tr("New Project"), _mainWindow, &MainWindow::newProject);
    action->setShortcut(Qt::CTRL + Qt::Key_N);

    // Load Project action
    action = menu->addAction(tr("Load Project"), _mainWindow, &MainWindow::loadProject);
    action->setShortcut(Qt::CTRL + Qt::Key_L);

    // Save Project action
    action = menu->addAction(tr("Save Projet"), _mainWindow, &MainWindow::saveProject);
    action->setShortcut(Qt::CTRL + Qt::Key_S);

    // Export Project action
    action = menu->addAction(tr("Export Projet"), _mainWindow, &MainWindow::exportProject);
    action->setShortcut(Qt::CTRL + Qt::Key_O);

    menu->addSeparator();

    // Settings action
    action = menu->addAction(tr("&Settings"), _mainWindow, &MainWindow::settings);
    action->setShortcut(Qt::CTRL + Qt::Key_T);

    // Quit action
    action = menu->addAction(tr("&Quit"), _mainWindow, &MainWindow::close);
    action->setShortcut(Qt::CTRL + Qt::Key_Q);
}
