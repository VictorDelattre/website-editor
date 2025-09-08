#include "MainMenu/MainMenuCentralWidget.hpp"

#include "MainWindow.hpp"

#include "Global/MenuWidget/ApplicationInfoWidget.hpp"
#include "Global/MenuWidget/LoadProjectWidget.hpp"
#include "Global/MenuWidget/NewProjectWidget.hpp"
#include "Global/MenuWidget/SettingsWidget.hpp"

/*!
 * \class MainMenuCentralWidget
 * \brief The MainMenuCentralWidget class represents the central widget of the main menu.
 *
 * The MainMenuCentralWidget class is responsible for displaying different menu options
 * in the main menu of the application. It contains widgets for displaying application
 * information, creating new projects, loading existing projects, and configuring settings.
 * The widget uses a stacked layout to switch between different menu options based on user
 * interaction.
 */

/*!
 * Constructs a MainMenuCentralWidget object with the given \p mainWindow as the parent widget.
 *
 * \param mainWindow The parent MainWindow object.
 */
MainMenuCentralWidget::MainMenuCentralWidget(MainWindow *mainWindow)
    : QWidget(mainWindow)
    , _stackedLayout(new QStackedLayout(this))
{
    _stackedLayout->addWidget(new ApplicationInfoWidget(this));
    _stackedLayout->addWidget(new NewProjectWidget(mainWindow, this));
    _stackedLayout->addWidget(new LoadProjectWidget(mainWindow, this));
    _stackedLayout->addWidget(new SettingsWidget(mainWindow, this));
    _stackedLayout->setCurrentIndex(0);

    setLayout(_stackedLayout);
}

/*!
 * Displays the application information widget in the main menu.
 * This is triggered when the corresponding menu option is selected.
 */
void MainMenuCentralWidget::info()
{
    _stackedLayout->setCurrentIndex(0);
}

/*!
 * Displays the new project widget in the main menu.
 * This is triggered when the corresponding menu option is selected.
 */
void MainMenuCentralWidget::newProject()
{
    _stackedLayout->setCurrentIndex(1);
}

/*!
 * Displays the load project widget in the main menu.
 * This is triggered when the corresponding menu option is selected.
 */
void MainMenuCentralWidget::loadProject()
{
    _stackedLayout->setCurrentIndex(2);
}

/*!
 * Displays the settings widget in the main menu.
 * This is triggered when the corresponding menu option is selected.
 */
void MainMenuCentralWidget::settings()
{
    _stackedLayout->setCurrentIndex(3);
}
