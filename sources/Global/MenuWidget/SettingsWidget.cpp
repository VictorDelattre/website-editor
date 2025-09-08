#include "Global/MenuWidget/SettingsWidget.hpp"

#include "MainWindow.hpp"

/*!
 * \class SettingsWidget
 * \brief The SettingsWidget class represents a widget for configuring application settings.
 *
 * The SettingsWidget class provides a user interface for configuring application settings.
 * It allows the user to change the application directory by selecting a new directory path.
 * The widget also provides an "Apply" button to save the changes and close the widget.
 */

/*!
 * Constructs a SettingsWidget object with the given \p mainWindow and \p parent.
 *
 * \param mainWindow The MainWindow object.
 * \param parent     The parent widget.
 */
SettingsWidget::SettingsWidget(MainWindow *mainWindow, QWidget *parent)
    : MenuWidget(tr("Settings"), mainWindow, parent)
{
    QLineEdit *directoryLineEdit(new QLineEdit(_mainWindow->applicationPath(), this));
    connect(this, &SettingsWidget::pathChanged, directoryLineEdit, &QLineEdit::setText);
    _formLayout->addRow(tr("Application directory:"), directoryLineEdit);

    QWidget *directoryWidget(new QWidget(this));
    QHBoxLayout *directoryLayout(new QHBoxLayout(directoryWidget));
    QToolButton *directoryToolButton(new QToolButton(directoryWidget));
    directoryToolButton->setIcon(QIcon(":/resources/icons/Button/folder.png"));
    connect(directoryToolButton, &QToolButton::pressed, this, &SettingsWidget::chooseDirectory);
    directoryLayout->addWidget(directoryToolButton);

    QPushButton *applyButton(new QPushButton(tr("Apply"), directoryWidget));
    connect(applyButton, &QPushButton::pressed, [this, directoryLineEdit]() {
        QString newPath(directoryLineEdit->text());
        updateDirectory(newPath);
        emit close();
    });
    directoryLayout->addWidget(applyButton);
    directoryLayout->setContentsMargins(0, 0, 0, 0);
    directoryWidget->setLayout(directoryLayout);
    _formLayout->addWidget(directoryWidget);

    Theme applicationTheme(mainWindow->applicationTheme());
    QHBoxLayout *radioLayout(new QHBoxLayout());
    QButtonGroup *buttonGroup(new QButtonGroup(this));
    buttonGroup->setExclusive(true);

    QRadioButton *radioButton(new QRadioButton(tr("Dark"), this));
    if (applicationTheme == Theme::DARK) radioButton->setChecked(true);
    connect(radioButton, &QRadioButton::pressed, [mainWindow]() {
        mainWindow->setApplicationTheme(Theme::DARK);
    });
    buttonGroup->addButton(radioButton);
    radioLayout->addWidget(radioButton);

    radioButton = new QRadioButton(tr("Light"), this);
    if (applicationTheme == Theme::LIGHT) radioButton->setChecked(true);
    connect(radioButton, &QRadioButton::pressed, [mainWindow]() {
        mainWindow->setApplicationTheme(Theme::LIGHT);
    });
    buttonGroup->addButton(radioButton);
    radioLayout->addWidget(radioButton);

    _formLayout->addRow(tr("Application theme:"), radioLayout);

    setMinimumWidth(600);
    setMinimumWidth(600);
}

/*!
 * Updates the application directory to the specified \p newPath.
 *
 * \param newPath The new application directory path.
 */
void SettingsWidget::updateDirectory(QString const& newPath)
{
    QString oldApplicationPath(_mainWindow->applicationPath());
    QString newApplicationPath(newPath);
    if (!newApplicationPath.endsWith("/WebsiteEditor")) newApplicationPath += "/WebsiteEditor";
    QDir directory;
    if (!directory.exists(oldApplicationPath)) {
        _mainWindow->criticalError(tr("Can't find the application path: ") + oldApplicationPath);
        return;
    }
    if (directory.exists(newApplicationPath)) {
        _mainWindow->criticalError(tr("The provided path is already taken: ") + newApplicationPath);
        return;
    }

    bool success(QFile::rename(oldApplicationPath, newApplicationPath));
    if (!success) {
        _mainWindow->criticalError(tr("An error occurred when changing the application path"));
        return;
    }

    QSettings settings;
    settings.setValue("applicationPath", newApplicationPath);
    _mainWindow->setApplicationPath(newApplicationPath);
    emit pathChanged(newApplicationPath);
}

/*!
 * Opens a file dialog to choose a new directory for the application.
 * If a directory is selected, updates the application directory with the selected path.
 */
void SettingsWidget::chooseDirectory()
{
    QString dirPath = QFileDialog::getExistingDirectory(this, tr("Select Directory"), _mainWindow->applicationPath());
    if (!dirPath.isEmpty()) {
        updateDirectory(dirPath);
    }
    emit close();
}
