#include "Global/ElementPreview.hpp"

#include "Global/CustomStyle.hpp"

#include "MainWindow.hpp"

/*!
 * \class ElementPreview
 * \brief The ElementPreview class represents a preview widget for an element.
 *
 * The ElementPreview class provides a visual representation of an element with a title
 * and an optional icon. It is used to display previews of elements in various contexts,
 * such as in a list or grid view. The widget supports mouse events for interaction, such
 * as hovering and clicking.
 */

/*!
 * Constructs an ElementPreview object with the given \p title, \p description, and \p parent.
 *
 * \param title       The title of the element.
 * \param description The description of the element.
 * \param parent      The parent widget.
 */
ElementPreview::ElementPreview(QString const& titleID, QString const& title, QString const& description, QWidget *parent)
    : QFrame(parent)
    , _titleLabel(new QLabel(title, this))
    , _title(title)
    , _titleID(titleID)
    , _description(description)
{
    QVBoxLayout *mainLayout(new QVBoxLayout(this));

    _titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(_titleLabel);

    updateStyle();
    setLayout(mainLayout);
    setMouseTracking(true);
}

/*!
 * Constructs an ElementPreview object with the given \p pixmap, \p title, \p description, and \p parent.
 *
 * \param pixmap      The icon pixmap of the element.
 * \param title       The title of the element.
 * \param description The description of the element.
 * \param parent      The parent widget.
 */
ElementPreview::ElementPreview(QString const& titleID, QString const& title, QString const& description, QPixmap const& pixmap, QWidget *parent)
    : QFrame(parent)
    , _titleLabel(new QLabel(title, this))
    , _title(title)
    , _titleID(titleID)
    , _description(description)
{
    QVBoxLayout *mainLayout(new QVBoxLayout(this));

    QLabel *iconLabel(new QLabel(this));
    iconLabel->setPixmap(pixmap);
    iconLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(iconLabel);

    _titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(_titleLabel);

    updateStyle();
    setLayout(mainLayout);
    setMouseTracking(true);
}

void ElementPreview::updateStyle()
{
    CustomStyle *customstyle(qobject_cast<CustomStyle*>(QApplication::style()));
    QList<QString> colors(customstyle->getColors());
    _hoverColor = colors.at(0);
    _clickColor = colors.at(1);
    _backgroundColor = colors.at(2);
    _textColor = colors.at(3);
    _elementColor = colors.at(4);

    QString StyleSheet(QString("QFrame {"
                               "  border-radius: 10px;"
                               "  background-color: %1;"
                               "}").arg(_elementColor));
    setStyleSheet(StyleSheet);

    QString TextStyleSheet(QString("color: %1;").arg(_textColor));
    _titleLabel->setStyleSheet(TextStyleSheet);

    update();
}

/*!
 * Handles the event when the mouse enters the widget.
 *
 * \param event The event object.
 */
void ElementPreview::enterEvent(QEvent *event)
{
    QString originalStyleSheet(styleSheet());
    QString updatedStyleSheet(originalStyleSheet.replace(QRegularExpression(QString("background-color: %1;").arg(_elementColor)), QString("background-color: %1;").arg(_hoverColor)));
    setStyleSheet(updatedStyleSheet);

    emit hoveredIn(_description);
    QFrame::enterEvent(event);
}

/*!
 * Handles the event when the mouse leaves the widget.
 *
 * \param event The event object.
 */
void ElementPreview::leaveEvent(QEvent *event)
{
    QString originalStyleSheet(styleSheet());
    QRegularExpression regex(QString("background-color:\\s*%1;|background-color:\\s*%2;").arg(_hoverColor).arg(_clickColor));
    QString updatedStyleSheet = originalStyleSheet.replace(regex, QString("background-color: %1;").arg(_elementColor));
    setStyleSheet(updatedStyleSheet);

    emit hoveredOut();
    QFrame::leaveEvent(event);
}

/*!
 * Handles the event when a mouse button is pressed on the widget.
 *
 * \param event The event object.
 */
void ElementPreview::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QString originalStyleSheet(styleSheet());
        QString updatedStyleSheet = originalStyleSheet.replace(QString("background-color: %1;").arg(_hoverColor), QString("background-color: %1;").arg(_clickColor));
        setStyleSheet(updatedStyleSheet);

        emit pressed(_titleID, _description);
    }

    QFrame::mousePressEvent(event);
}
