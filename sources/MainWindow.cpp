#include "MainWindow.hpp"

#include "EditMenu/ElementDescriptionDockWidget.hpp"
#include "EditMenu/ElementStyleDockWidget.hpp"
#include "EditMenu/ElementCanvas.hpp"
#include "EditMenu/ExpanderPanel.hpp"
#include "EditMenu/WebsiteEditor.hpp"
#include "EditMenu/EditMenuBar.hpp"

#include "Global/MenuWidget/LoadProjectWidget.hpp"
#include "Global/MenuWidget/NewProjectWidget.hpp"
#include "Global/MenuWidget/SettingsWidget.hpp"
#include "Global/CustomMenuBar.hpp"
#include "Global/CustomStyle.hpp"

#include "MainMenu/MainMenuCentralWidget.hpp"
#include "MainMenu/MainMenuBar.hpp"
#include "MainMenu/MenuRibbon.hpp"

/*!
 * \class MainWindow
 * \brief The MainWindow class represents the main window of the application.
 *
 * The MainWindow class serves as the main interface for the application. It provides
 * functionalities for creating, loading, and saving projects, as well as configuring
 * application settings. The window can switch between different menus, such as the
 * main menu and the website editing menu, depending on the current context.
 */

QString MainWindow::_applicationPath;
Theme MainWindow::_applicationTheme;

/*!
 * Constructs a MainWindow object with the given \p parent.
 *
 * \param parent The parent widget.
 */
MainWindow::MainWindow(CustomStyle *customStyle, QWidget *parent)
    : QMainWindow(parent)
    , _customStyle(customStyle)
    , _websiteEditor(nullptr)
    , _menuBar(nullptr)
    , _toolBar(nullptr)
{
    QSettings settings;
    if (settings.contains("applicationPath")) {
        QString applicationPath(settings.value("applicationPath").toString());
        MainWindow::_applicationPath = applicationPath;
    } else {
        QString newApplicationPath(QDir::homePath() + "/Documents/WebsiteEditor");
        setApplicationPath(newApplicationPath);
    }

    if (settings.contains("applicationTheme")) {
        Theme applicationTheme(static_cast<Theme>(settings.value("applicationTheme").toInt()));
        MainWindow::_applicationTheme = applicationTheme;
    } else {
        // Get the palette from the application
        QPalette palette = QApplication::palette();

        // Get the color group for the current widget state
        QPalette::ColorGroup colorGroup = QPalette::Active;

        // Get the color role for the foreground (text) color
        QPalette::ColorRole colorRole = QPalette::WindowText;

        // Get the color for the specified color group and role
        QColor color = palette.color(colorGroup, colorRole);

        // Determine if the color is dark or light
        bool isDarkTheme = color.lightnessF() < 0.5;

        if (isDarkTheme) {
            setApplicationTheme(Theme::DARK);
        } else {
            setApplicationTheme(Theme::LIGHT);
        }
    }


    QDir directory;
    if (!directory.exists(MainWindow::_applicationPath)) {
        QString projectsPath(MainWindow::_applicationPath + "/Projects");
        if (directory.mkpath(projectsPath)) {
            // Success
        } else {
            criticalError(tr("Couldn't create directory: ") + projectsPath);
        }

        QString customPath(MainWindow::_applicationPath + "/Custom");
        if (directory.mkpath(customPath)) {
            // Success
        } else {
            criticalError(tr("Couldn't create directory: ") + customPath);
        }
    }

    setWindowIcon(QIcon(":/resources/icons/app.png"));
    setWindowTitle("Website Editor");
    setupApplicationStyle();
    setupMainMenu();
    setMinimumSize(900, 400);
    move(700, 200);
}

/*!
 * Returns the application path.
 *
 * \return The application path.
 */
QString MainWindow::applicationPath() const
{
    return MainWindow::_applicationPath;
}

/*!
 * Sets the application path to \p newApplicationPath.
 *
 * \param newApplicationPath The new application path to be set.
 */
void MainWindow::setApplicationPath(QString const& newApplicationPath)
{
    QSettings settings;
    settings.setValue("applicationPath", newApplicationPath);

    MainWindow::_applicationPath = newApplicationPath;
}

/*!
 * Returns the application theme.
 *
 * \return The application theme.
 */
Theme MainWindow::applicationTheme() const
{
    return MainWindow::_applicationTheme;
}

/*!
 * Sets the application theme to \p newApplicationTheme.
 *
 * \param newApplicationTheme The new application theme to be set.
 */
void MainWindow::setApplicationTheme(Theme newApplicationTheme)
{
    int newApplicationThemeToInt(static_cast<int>(newApplicationTheme));
    QSettings settings;
    settings.setValue("applicationTheme", newApplicationThemeToInt);

    MainWindow::_applicationTheme = newApplicationTheme;

    _customStyle->setTheme(newApplicationTheme);
    setStyleSheet(_customStyle->getstylesheet());
    QApplication::setStyle(_customStyle);
    QApplication::style()->unpolish(this);
    QApplication::style()->polish(this);
    update();
    emit applicationStyleChanged();
}

/*!
 * Displays a critical error message box with the given \p message.
 *
 * \param message The error message to be displayed.
 */
void MainWindow::criticalError(QString const& message)
{
    QMessageBox::critical(this, tr("Error"), message);
}

/*!
 * Sets up the dock widgets for description and style editing.
 */
void MainWindow::setupDockWidgets()
{
    ElementDescriptionDockWidget *elementDescriptionDockWidget(new ElementDescriptionDockWidget(tr("Description..."), this));
    if (_websiteEditor != nullptr) {
        connect(_websiteEditor->elementCanvas(), &ElementCanvas::changeDescription, elementDescriptionDockWidget, &ElementDescriptionDockWidget::updateText);
    }
    addDockWidget(Qt::RightDockWidgetArea, elementDescriptionDockWidget);
    _dockWidgets.append(elementDescriptionDockWidget);

    ElementStyleDockWidget *elementStyleDockWidget(new ElementStyleDockWidget(this));
    if (_websiteEditor != nullptr) {
        connect(elementStyleDockWidget, &ElementStyleDockWidget::changeStyle, _websiteEditor->elementCanvas(), &ElementCanvas::changeSelectedElementStyle);
    }
    addDockWidget(Qt::RightDockWidgetArea, elementStyleDockWidget);
    _dockWidgets.append(elementStyleDockWidget);
}

/*!
 *
 */
void MainWindow::setupApplicationStyle()
{
    _customStyle->setTheme(MainWindow::_applicationTheme);
    setStyleSheet(_customStyle->getstylesheet());

    QApplication::setStyle(_customStyle);
    QApplication::style()->unpolish(this);
    QApplication::style()->polish(this);
    update();
}

/*!
 * Clears all existing menu, toolbar, central widget, and dock widgets.
 */
void MainWindow::clearAll()
{
    if (_websiteEditor != nullptr) {
        _websiteEditor->deleteLater();
    }
    if (_menuBar != nullptr) {
        _menuBar->reset();
    }
    if (_toolBar != nullptr) {
        _toolBar->deleteLater();
    }
    if (centralWidget() != nullptr) {
        centralWidget()->deleteLater();
    }
    if (!_dockWidgets.isEmpty()) {
        for (auto dockWidget : _dockWidgets) {
            dockWidget->deleteLater();
        }
        _dockWidgets.clear();
    }
}

/*!
 * Opens a dialog to create a new project.
 */
void MainWindow::newProject()
{
    QDialog dialog(this);
    QVBoxLayout dialogLayout(&dialog);
    NewProjectWidget newProjectWidget(this);
    dialogLayout.addWidget(&newProjectWidget);
    dialog.setLayout(&dialogLayout);
    dialog.setFixedSize(dialog.minimumSize());
    dialog.setWindowTitle(tr("New Project"));
    connect(&newProjectWidget, &NewProjectWidget::close, &dialog, &QDialog::accept);
    dialog.exec();
}

/*!
 * Opens a dialog to load an existing project.
 */
void MainWindow::loadProject()
{
    QDialog dialog(this);
    QVBoxLayout dialogLayout(&dialog);
    LoadProjectWidget loadProjectWidget(this);
    dialogLayout.addWidget(&loadProjectWidget);
    dialog.setLayout(&dialogLayout);
    dialog.setFixedSize(dialog.minimumSize());
    dialog.setWindowTitle(tr("Load Project"));
    connect(&loadProjectWidget, &LoadProjectWidget::close, &dialog, &QDialog::accept);
    dialog.exec();
}

/*!
 * Saves the current project.
 */
void MainWindow::saveProject()
{
    // Implementation for saving the current project
     _websiteEditor->saveWebPage();
}

/*!
 * Opens a file dialog to select a directory for exporting the project.
 * If a directory is selected, performs the desired operations with the selected directory.
 */
void MainWindow::exportProject()
{
    QString dirPath = QFileDialog::getExistingDirectory(this, tr("Select Directory"), QDir::homePath());
    if (!dirPath.isEmpty()) {
        _websiteEditor->saveWebPage(dirPath);
    } else {
        // Directory path is empty, the user canceled the selection
        // Handle this case accordingly
    }
}

/*!
 * Opens a dialog to configure application settings.
 */
void MainWindow::settings()
{
    QDialog dialog(this);
    QVBoxLayout dialogLayout(&dialog);
    SettingsWidget settingsWidget(this);
    dialogLayout.addWidget(&settingsWidget);
    dialog.setLayout(&dialogLayout);
    dialog.setFixedSize(dialog.minimumSize());
    dialog.setWindowTitle(tr("Settings"));
    connect(&settingsWidget, &SettingsWidget::close, &dialog, &QDialog::accept);
    dialog.exec();
}

/*!
 * Sets up the main menu and toolbar for the application's main view.
 */
void MainWindow::setupMainMenu()
{
    clearAll();

    _toolBar = new QToolBar(tr("Menu"), this);
    _toolBar->setMovable(false);
    _toolBar->setFixedWidth(120);

    MainMenuCentralWidget *centralWidget(new MainMenuCentralWidget(this));
    setCentralWidget(centralWidget);

    MenuRibbon *menuRibbon(new MenuRibbon(centralWidget, this, _toolBar));
    _toolBar->addWidget(menuRibbon);

    _menuBar = new MainMenuBar(this);
    setMenuBar(_menuBar);

    addToolBar(Qt::LeftToolBarArea, _toolBar);

    // Need to find center of screen
//    setMinimumSize(900, 400);
//    move(700, 200);
}

/*!
 * Sets up the UI elements and dock widgets for the website editing menu.
 *
 * \param projectPath The path of the project to be loaded.
 */
void MainWindow::setupEditMenu(QString const& projectPath)
{
    clearAll();

    _toolBar = new QToolBar(tr("Elements"), this);
    _toolBar->setMovable(false);
    _toolBar->setFixedWidth(250);

    _websiteEditor = new WebsiteEditor(projectPath, this);
    setCentralWidget(_websiteEditor);

    ExpanderPanel *expanderPanel(new ExpanderPanel(_websiteEditor, _toolBar));
    _toolBar->addWidget(expanderPanel);

    _menuBar = new EditMenuBar(_websiteEditor, this);
    setMenuBar(_menuBar);

    addToolBar(Qt::LeftToolBarArea, _toolBar);
    setupDockWidgets();

    // Need to find center of screen
//    setMinimumSize(900, 400);
//    move(700, 200);
}
