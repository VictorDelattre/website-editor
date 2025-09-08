#include "Global/TemplatePanel.hpp"

#include "Global/ElementPreview.hpp"
#include "Global/MenuWidget/NewProjectWidget.hpp"

#include "MainWindow.hpp"

/*!
 * \class TemplatePanel
 * \brief The TemplatePanel class represents a panel for displaying templates.
 *
 * The TemplatePanel class provides a panel for displaying templates. It is used in the
 * context of creating a new project to allow the user to select a template for the project.
 * The panel displays template previews with titles and descriptions, and allows the user
 * to select a template by clicking on a preview.
 */

/*!
 * Constructs a TemplatePanel object with the given \p customTemplatesPath, \p maxCol, and \p newProjectWidget.
 *
 * \param customTemplatesPath The path to the directory containing custom templates.
 * \param maxCol              The maximum number of columns for displaying templates.
 * \param newProjectWidget    The parent NewProjectWidget.
 */
TemplatePanel::TemplatePanel(QString const& customTemplatesPath, uint maxCol, NewProjectWidget *newProjectWidget)
    : QWidget(newProjectWidget)
    , _newProjectWidget(newProjectWidget)
    , _mainLayout(new QGridLayout(this))
    , _customTemplatesPath(customTemplatesPath)
    , _maxCol(maxCol)
{
    addTemplates();

    setLayout(_mainLayout);
}

/*!
 * Returns the name of the selected template.
 *
 * \return The name of the selected template.
 */
QString TemplatePanel::templateName() const
{
    return _selected;
}

/*!
 * Sets the selected template to the specified \p name.
 *
 * \param name The name of the template to select.
 */
void TemplatePanel::selectTemplate(QString const& name)
{
    _selected = name;
}

/*!
 * Adds an element preview with the given \p title and \p description to the template panel.
 *
 * \param title       The title of the element preview.
 * \param description The description of the element preview.
 */
void TemplatePanel::addElementPreview(QString const& titleID, QString const& title, QString const& description)
{
    int count(layout()->count());
    int row(count / _maxCol);
    int col(count % _maxCol);

    ElementPreview *elementPreview(new ElementPreview(titleID, title, description, this));
    _mainLayout->addWidget(elementPreview, row, col);
    // connecter la template selectionnee au NewProjectWidget
    // ajouter tooltip pour les hover
//    connect(elementPreview, &ElementPreview::hoveredIn, _websiteEditor, &WebsiteEditor::displayToolTip);
//    connect(elementPreview, &ElementPreview::hoveredOut, _websiteEditor, &WebsiteEditor::hideToolTip);
    connect(elementPreview, &ElementPreview::pressed, _newProjectWidget, &NewProjectWidget::loadTemplate);
    connect(elementPreview, &ElementPreview::pressed, this, &TemplatePanel::selectTemplate);
    connect(_newProjectWidget->mainWindow(), &MainWindow::applicationStyleChanged, elementPreview, &ElementPreview::updateStyle);
}

/*!
 * Adds the available templates to the template panel.
 *
 * The available templates include the built-in templates and any custom templates located
 * in the custom templates directory. Each template is represented by an element preview
 * with a title and description.
 */
void TemplatePanel::addTemplates()
{
    // chercher toutes les templates existantes
    addElementPreview("none", tr("None"), tr("Desc"));
    addElementPreview("basic", tr("Basic"), tr("Desc"));
    addElementPreview("classic-cold", tr("Classic Cold"), tr("Desc"));
    addElementPreview("classic-neutral", tr("Classic Neutral"), tr("Desc"));
    addElementPreview("classic-warm", tr("Classic Warm"), tr("Desc"));
    addElementPreview("hard", tr("Hard"), tr("Desc"));

    QDir directory(_customTemplatesPath);
    QStringList fileNames(directory.entryList(QDir::Files));
    for (auto fileName : fileNames) {
        addElementPreview(fileName, fileName, "Desc");
    }
}
