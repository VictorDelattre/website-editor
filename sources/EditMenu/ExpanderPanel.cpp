#include "EditMenu/ExpanderPanel.hpp"

#include "EditMenu/ElementCanvas.hpp"
#include "EditMenu/WebsiteEditor.hpp"
#include "EditMenu/Expander.hpp"

#include "Global/ElementPreview.hpp"

#include "MainWindow.hpp"

/*!
 * \class ExpanderPanel
 * \brief The ExpanderPanel class represents a panel that displays expandable elements in a tree-like structure.
 *
 * The ExpanderPanel class is derived from QTreeWidget and provides a user interface for displaying expandable
 * elements categorized into different types. It is used within the website editing menu of the application.
 */

/*!
 * Constructs an ExpanderPanel object with the given \p websiteEditor and \p parent.
 *
 * \param websiteEditor The WebsiteEditor object associated with the ExpanderPanel.
 * \param parent        The parent widget.
 */
ExpanderPanel::ExpanderPanel(WebsiteEditor *websiteEditor, QWidget *parent)
    : QTreeWidget(parent)
    , _websiteEditor(websiteEditor)
{
    setRootIsDecorated(false);
    setHeaderHidden(true);
    setIndentation(11);

    addExpanders();
}

/*!
 * Returns the icon pixmap for the specified \p type.
 *
 * \param type The type of the icon.
 * \return The icon pixmap.
 */
QPixmap ExpanderPanel::iconPixmap(QString const& type) const
{
    return QPixmap(":/resources/icons/" + type + ".png").scaled(QSize(30, 30), Qt::KeepAspectRatio);
}

/*!
 * Adds an ElementPreview widget to the specified \p expander with the given \p pixmap, \p title, and \p description.
 *
 * \param expander    The Expander widget.
 * \param pixmap      The pixmap icon of the element.
 * \param title       The title of the element.
 * \param description The description of the element.
 */
void ExpanderPanel::addElementPreview(Expander *expander, QString const& titleID, QString const& title, QString const& description, QPixmap const& pixmap)
{
    ElementPreview *elementPreview(new ElementPreview(titleID, title, description, pixmap, this));
    connect(elementPreview, &ElementPreview::hoveredIn, _websiteEditor, &WebsiteEditor::displayToolTip);
    connect(elementPreview, &ElementPreview::hoveredOut, _websiteEditor, &WebsiteEditor::hideToolTip);
    connect(elementPreview, &ElementPreview::pressed, _websiteEditor, &WebsiteEditor::hideToolTip);
    connect(elementPreview, &ElementPreview::pressed, _websiteEditor->elementCanvas(), &ElementCanvas::addElementBlock);
    connect(_websiteEditor->mainWindow(), &MainWindow::applicationStyleChanged, elementPreview, &ElementPreview::updateStyle);
    expander->addWidget(elementPreview);
}

/*!
 * Adds expanders and their associated element previews to the ExpanderPanel.
 */
void ExpanderPanel::addExpanders()
{
    QMap<QString, QVector<Element>> elementsMap({
        {"Text", {
            {"Paragraph", tr("Paragraph"), tr("A block of text that is separated from adjacent blocks of text by vertical white space.")},
            {"Title", tr("Title"), tr("A graphical element that is displayed on a webpage.")}
//           {"Bold", tr("Bold"), tr("Text that is visually emphasized and displayed in a bold typeface.")},
//           {"Italic", tr("Italic"), tr("Text that is visually emphasized and displayed in an italic typeface.")},
//           {"Underline", tr("Underline"), tr("Text that is visually emphasized with a line underneath it.")},
//           {"Hyperlink", tr("Hyperlink"), tr("A clickable link that redirects the user to another page or location.")}
        }},
//        {"Button", {
//           {"CheckBox", tr("CheckBox"), tr("A selectable option that allows the user to choose one or more values from a set of options.")},
//           {"Button", tr("Button"), tr("A clickable button that performs an action when clicked.")},
//           {"Radio", tr("Radio"), tr("A set of selectable options where only one option can be selected at a time.")},
//           {"Submit", tr("Submit"), tr("A button that submits a form to a server.")},
//           {"Reset", tr("Reset"), tr("A button that resets a form to its default values.")}
//        }},
        {"Form", {
            {"CheckBox", tr("CheckBox"), tr("A selectable option that allows the user to choose one or more values from a set of options.")},
            {"Button", tr("Button"), tr("A clickable button that performs an action when clicked.")},
            {"Radio", tr("Radio"), tr("A set of selectable options where only one option can be selected at a time.")},
            {"Submit", tr("Submit"), tr("A button that submits a form to a server.")},
            {"Reset", tr("Reset"), tr("A button that resets a form to its default values.")},
            {"Text", tr("Text"), tr("An input field that allows the user to enter a short text string.")},
            {"Number", tr("Number"), tr("An input field that allows the user to enter a numerical value.")},
            {"Password", tr("Password"), tr("An input field that allows the user to enter a password, with the characters being masked for security.")},
            {"Date", tr("Date"), tr("An input field that allows the user to enter a date value.")},
            {"Email", tr("Email"), tr("An input field that allows the user to enter an email address.")},
            {"Tel", tr("Tel"), tr("An input field that allows the user to enter a phone number.")},
            {"File", tr("File"), tr("An input field that allows the user to select a file for uploading.")},
            {"Search", tr("Search"), tr("An input field that allows the user to search for content.")}
        }},
        {"Media", {
            {"Image", tr("Image"), tr("A graphical element that is displayed on a webpage.")},
            {"Video", tr("Video"), tr("A multimedia element that plays video.")},
            {"Audio", tr("Audio"), tr("A multimedia element that plays audio.")}
        }},
        {"Element", {
            {"Table", tr("Table"), tr("A grid of rows and columns used to display data.")},
            {"Calendar", tr("Calendar"), tr("A widget used to display a calendar and allow the user to select dates.")},
            {"Group", tr("Group"), tr("A graphical element that is displayed on a webpage.")}
        }},
        {"List", {
            {"Ordered", tr("Ordered"), tr("A graphical element that is displayed on a webpage.")},
            {"Unordered", tr("Unordered"), tr("A graphical element that is displayed on a webpage.")}
        }}
    });

    QString elementsType;
    QString description;
    QString titleID;
    QPixmap pixmap;
    QString title;

    Expander *expander(nullptr);

    for (auto iterator(elementsMap.begin()); iterator != elementsMap.end(); iterator++) {

        elementsType = iterator.key();
        expander = new Expander(elementsType, 3, this);
        for (auto element : iterator.value()) {

            titleID = element.nameID;
            title = element.name;
            description = element.description;
            pixmap = iconPixmap(elementsType + "/" + element.nameID);
            addElementPreview(expander, titleID, title, description, pixmap);
        }
    }
}
