#include "Global/MenuWidget/NewProjectWidget.hpp"

#include "Global/TemplatePanel.hpp"

#include "MainWindow.hpp"

/*!
 * \class NewProjectWidget
 * \brief The NewProjectWidget class represents a widget for creating a new project.
 *
 * The NewProjectWidget class provides a user interface for creating a new project.
 * It allows the user to enter the project name, select a project template, and preview
 * the template overview. Once the necessary information is entered, the user can create
 * a new project with the specified name and template.
 */

/*!
 * Constructs a NewProjectWidget object with the given \p mainWindow and \p parent.
 *
 * \param mainWindow The MainWindow object.
 * \param parent     The parent widget.
 */
NewProjectWidget::NewProjectWidget(MainWindow* mainWindow, QWidget* parent)
    : MenuWidget(tr("New project"), mainWindow, parent)
    , _templateOverview(new QWebEngineView(this))
{
    QLineEdit* nameLineEdit(new QLineEdit(this));
    _formLayout->addRow(tr("Project name:"), nameLineEdit);

    QString customTemplatesPath(_mainWindow->applicationPath() + "/Custom");
    TemplatePanel* templatePanel(new TemplatePanel(customTemplatesPath, 5, this));
    _formLayout->addRow(tr("Project template:"), templatePanel);

    _templateOverview->load(QUrl(QStringLiteral("qrc:/resources/templates/test.xhtml")));
    _templateOverview->setMinimumSize(600, 300);
    _templateOverview->setZoomFactor(0.8);
    _formLayout->addRow(tr("Template overview:"), _templateOverview);

    QPushButton* createButton(new QPushButton(tr("Create"), this));
    connect(createButton, &QPushButton::pressed, [this, nameLineEdit, templatePanel]() {
        QString name = nameLineEdit->text();
        QString templateName = templatePanel->templateName();
        createNewProject(name, templateName);
        emit close();
    });
    _formLayout->addWidget(createButton);
}

/*!
 * Finds the path of the template with the given \p templateName.
 *
 * \param templateName The name of the template.
 * \return The path of the template file.
 */
QString NewProjectWidget::findTemplatePath(QString const& templateName)
{
    QString resourcePath = ":/resources/templates/css/" + templateName + ".css";
    QFile resourceFile(resourcePath);
    if (resourceFile.exists()) {
        return resourcePath;
    }

    QString customPath = _mainWindow->applicationPath() + "/Custom/" + templateName + ".css";
    QFile customFile(customPath);
    if (customFile.exists()) {
        return customPath;
    }

    return "";
}

/*!
 * Loads the template with the given \p title in the template overview.
 *
 * \param title The title of the template.
 */
void NewProjectWidget::loadTemplate(QString const& title)
{
    QString script;
    if (title == "none") {
        script = "document.querySelector('link[rel=\"stylesheet\"]').removeAttribute('href');";
    } else {
        script = "document.querySelector('link[rel=\"stylesheet\"]').setAttribute('href', 'css/" + title + ".css');";
    }

    _templateOverview->page()->runJavaScript(script);
}

/*!
 * Creates a new project with the given \p name and \p templateName.
 *
 * \param name         The name of the project.
 * \param templateName The name of the project template.
 */
void NewProjectWidget::createNewProject(QString const& name, QString const& templateName)
{
    if (name.isEmpty()) {
        _mainWindow->criticalError(tr("Can't create a nameless project"));
        return;
    }

    // trouver la template, la copier dans le nouveau dossier et l'importer en début de xhtml
    QString projectsPath(_mainWindow->applicationPath() + "/Projects");
    QString newProjectPath(projectsPath + "/" + name);
    QString newProjectStylePath(newProjectPath + "/css");
    QString newProjectResourcesPath(newProjectPath + "/resources");
    QDir directory;
    if (directory.mkpath(newProjectStylePath) && directory.mkpath(newProjectResourcesPath)) {
        // Le dossier a été créé avec succès
        // Créer les fichiers de base (la template css et le index.xhtml)
        // Create the file
        QString templatePath(findTemplatePath(templateName));
        if (templatePath == "") {
            _mainWindow->criticalError(tr("Can't find the template file: ") + templateName);
            return;
        }

        QFile templateSourceFile(templatePath);
        QString templateDestinationPath(newProjectStylePath + "/" + templateName + ".css");

        // Check if the source file exists and is readable
        if (templateSourceFile.exists() && templateSourceFile.open(QIODevice::ReadOnly)) {

            // Create a QFile object for the destination file
            QFile destinationFile(templateDestinationPath);

            // Check if the destination file already exists
            if (destinationFile.exists()) {
                // If the destination file already exists, remove it
                destinationFile.remove();
            }

            // Copy the contents of the source file to the destination file
            if (templateSourceFile.copy(templateDestinationPath)) {
                // File copied successfully
            } else {
                // Error while copying file
            }

            // Close the source file
            templateSourceFile.close();
        }

        QFile indexFile(newProjectPath + "/index.xhtml");
        if (!indexFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            _mainWindow->criticalError(tr("Can't write inside the new index.xhtml file"));
            return;
        }

        // Write the content
        QTextStream out(&indexFile);
//        out << "<!DOCTYPE html\n"
//            << "    PUBLIC \"-//W3C//DTD XHTML 1.0 Strict//EN\"\n"
//            << "    \"http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd\">\n"
//            << "<html xmlns=\"http://www.w3.org/1999/xhtml\">\n"
//            << "    <head>\n"
//            << "        <title>HTML5 Elements Overview</title>\n"
//            << "        <link rel=\"stylesheet\" type=\"text/css\" href=\"css/" + templateName + ".css\" />\n"
//            << "    </head>\n"
//            << "    <body>\n"
//            << "    </body>\n"
//            << "</html>\n";

        out << "<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.0 Strict//EN\"\n"
            << "\"http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd\">\n"
            << "<html xmlns=\"http://www.w3.org/1999/xhtml\" xml:lang=\"en\" lang=\"en\">\n"
            << "<head>\n"
            << "<meta http-equiv=\"Content-Type\" content=\"text/html; charset=utf-8\"/>\n"
            << "<title>" + name + "</title>\n"
            << "</head>\n"
            << "<body>\n"
            << "</body>\n"
            << "</html>\n";
        // Close the file
        indexFile.close();

        _mainWindow->setupEditMenu(newProjectPath);
    } else {
        // Impossible de créer le dossier
        // Gérer l'erreur
    }
}
