#include "Global/MenuWidget/LoadProjectWidget.hpp"

#include "MainWindow.hpp"

/*!
 * \class LoadProjectWidget
 * \brief The LoadProjectWidget class represents a widget for loading projects.
 *
 * The LoadProjectWidget class provides a user interface for selecting and loading
 * existing projects. It displays a combo box with a list of available projects
 * and a load button to initiate the loading process. The selected project will be
 * loaded into the main window for further editing.
 */

/*!
 * Constructs a LoadProjectWidget object with the given \p mainWindow and \p parent.
 *
 * \param mainWindow A pointer to the MainWindow object.
 * \param parent     The parent widget.
 */
LoadProjectWidget::LoadProjectWidget(MainWindow *mainWindow, QWidget *parent)
    : MenuWidget(tr("Load project"), mainWindow, parent)
{
//    QToolButton *toolButton = new QToolButton(this);
//    QMenu *menu = new QMenu(toolButton);
//    toolButton->setText(tr("Select"));
//    QMenu* menu = new QMenu(tr("Select"), this);
//    QListWidget* listWidget(new QListWidget(this));
    QComboBox *comboBox(new QComboBox(this));
    QString projectsPath(_mainWindow->applicationPath() + "/Projects");
    QDir directory(projectsPath);
    QStringList directories = directory.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
//    if (!directories.isEmpty()) {
//        selectedDirectory = directories[0];
//        for (const QString& directory : directories) {
//            qDebug() << directory;
//            QAction *action = menu->addAction(directory);
//            QObject::connect(action, &QAction::triggered, [=]() {
//                // Handle the menu item selection here
//                selectedDirectory = action->text();
//                // ...
//            });
//        }
//    } else {
//        QAction *action = menu->addAction(tr("You don't have any project"));
//        action->setEnabled(false);
//    }
//        selectedDirectory = directories[0];
//        for (const QString& directory : directories) {
//            QAction* action = new QAction(directory, this);
//            connect(action, &QAction::triggered, [this, directory]() {
//                selectedDirectory = directory;
//            });
//            menu->addAction(action);
//        }
//    } else {
//        QAction* action = new QAction(tr("You don't have any project"), this);
//        action->setEnabled(false);
//        menu->addAction(action);
//        menu->setEnabled(false);
//    }
//        for (const QString& directory : directories) {
//            QListWidgetItem* item(new QListWidgetItem(directory));
//            listWidget->addItem(item);
//        }
//    } else {
//        QListWidgetItem* item(new QListWidgetItem(tr("You don't have any project")));
//        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
//        listWidget->addItem(item);
//        listWidget->setDisabled(true);
//    }
    if (!directories.isEmpty()) {
        for (QString const& directory : directories) {
            comboBox->addItem(directory);
        }
    } else {
        comboBox->addItem(tr("You don't have any project"));
        comboBox->setDisabled(true);
    }
    _formLayout->addRow(tr("Project path:"), comboBox);

    QPushButton *loadButton(new QPushButton(tr("Load"), this));
    loadButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    if(directories.isEmpty()) {
        loadButton->setDisabled(true);
    }
    connect(loadButton, &QPushButton::pressed, [this, comboBox]() {
        QString name = comboBox->currentText();
        loadProject(name);
        emit close();
    });
    _formLayout->addWidget(loadButton);
}

/*!
 * Loads the project with the given \p name into the main window for editing.
 *
 * \param name The name of the project to be loaded.
 */
void LoadProjectWidget::loadProject(QString const& name)
{
    if (name.isEmpty()) {
        _mainWindow->criticalError(tr("Can't load a nameless project"));
        return;
    }

    QString projectsPath(_mainWindow->applicationPath() + "/Projects");
    QString projectPath(projectsPath + "/" + name);
    QDir directory;
    if (directory.exists(projectPath)) {
        _mainWindow->setupEditMenu(projectPath);
    } else {
        _mainWindow->criticalError(tr("Can't find directory: ") + projectPath);
    }
}
