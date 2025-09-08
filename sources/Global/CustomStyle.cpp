#include "Global/CustomStyle.hpp"



CustomStyle::CustomStyle(QStyle* style)
    : QProxyStyle(style)
    , _radius(10.0)

{



}

QString CustomStyle::getstylesheet(){
    QString styleSheetScroll = QString(
                                   "QScrollBar:vertical {"
                                   "    background: %1;"
                                   "    width: 15px;"
                                   "    margin: 12px 3px 15px 3px;"
                                   "    border: 1px transparent #2A2929;"
                                   "}"
                                   "QScrollBar::handle:vertical {"
                                   "    background: %2;"
                                   "    min-height: 15px;"
                                   "}"
                                   "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
                                   "    height: 0;"
                                   "    width: 0;"
                                   "}").arg(_elementColor).arg(_hoverColor);
    QString styleSheetTree = QString("QTreeView::branch {"
                                     "    background:none;"
                                     "    border: none;"
                                     "}"
                                     "QTreeView::branch:has-children:!has-siblings:closed,"
                                     "QTreeView::branch:closed:has-children:has-siblings {"
                                     "    image: none;"
                                     "}"
                                     "QTreeView::branch:open:has-children:!has-siblings,"
                                     "QTreeView::branch:open:has-children:has-siblings  {"
                                     "    image: none;"
                                     "}"
                                     "QTreeView::item:selected { background-color: %1; }"
                                     "QTreeView { background-color: %1;}").arg(_backgroundColor);
    QString stylesheetBackground = QString("QMainWindow,QDialog,QMenu,QRadioButton,QCheckBox,QRadioButton::indicator:checked,QCheckBox::indicator:checked{background-color: %1;}").arg(_backgroundColor);
    QString stylesheetText = QString("QLineEdit{color: black;} QLabel,QMenuBar,QMenu,QCheckBox,QTextEdit,QTableWidget,QRadioButton,QComboBox{color: %1;} ").arg(_textColor);
    QString stylesheetMenu = QString("QMenu::item:selected,QMenuBar::item:selected,QComboBox::item:selected{background-color: %1;}").arg(_hoverColor);
    QString stylesheetWhiteElement= QString("QLineEdit,QToolButton,QFile,QTextEdit,QComboBox,ElementCanvas{background-color: white;} QLineEdit:focus{border: 2px solid %1;} QRadioButton::indicator,QCheckBox::indicator{border-radius: 10px; background-color: %1;} QRadioButton::indicator:checked,QCheckBox::indicator:checked{border: 3px solid %1;}").arg(_elementColor);
    QString stylesheetElementCanvas = QString("ElementBlock,ElementBlockGroup QFrame{border: 1px solid black; background-color: %3;} QTextEdit{color: black;} QScrollBar:vertical{background: %1; width: 15px; margin: 12px 3px 15px 3px; border: 1px transparent #2A2929;} QScrollBar::handle:vertical{background: %2; min-height: 15px;} QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height: 0; width: 0;}").arg(_elementColor).arg(_hoverColor).arg(_backgroundColor);

    QString stylesheet =styleSheetScroll+styleSheetTree+stylesheetBackground+stylesheetText+stylesheetMenu+stylesheetWhiteElement+stylesheetElementCanvas;

    return stylesheet;
}




void CustomStyle::drawControl(QStyle::ControlElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const
{
    QPalette palette = QApplication::palette();
    palette.setColor(QPalette::Window, _backgroundColor);
    const_cast<QWidget*>(widget)->setPalette(palette);

        switch (element)
        {
        case QStyle::CE_PushButton:
            drawCustomButton(option, painter);
            break;
        case QStyle::CE_DockWidgetTitle:
            drawCustomDockWidget(option,painter);
            break;

        default:
            QProxyStyle::drawControl(element, option, painter, widget);
            break;
        }
}




void CustomStyle::drawCustomDockWidget(const QStyleOption* option, QPainter* painter)const{
    const QStyleOptionDockWidget* dockOption = qstyleoption_cast<const QStyleOptionDockWidget*>(option);
    if (dockOption && dockOption->state & QStyle::State_Enabled)
    {

        QRectF rect = dockOption->rect;
        QString text = dockOption->title;
        int whiteRectWidth = 30;
        int whiteRectHeight = rect.height();
        int whiteRectX = rect.right() - whiteRectWidth;
        int whiteRectY = rect.top();
        QRect whiteRect(whiteRectX, whiteRectY, whiteRectWidth, whiteRectHeight);

        painter->save();
        painter->fillRect(rect, _clickColor);
        painter->fillRect(whiteRect, Qt::white);
        drawText(painter, rect, _textColor, text);

        painter->restore();

    }
}
void CustomStyle::drawCustomMenu(const QStyleOption* option, QPainter* painter)const{
    if (const QStyleOptionMenuItem* menuItemOption = qstyleoption_cast<const QStyleOptionMenuItem*>(option))
    {
        QRectF rect = menuItemOption->rect;
        QString text = menuItemOption->text;

        painter->save();
        painter->fillRect(rect, _clickColor);
        drawText(painter, rect, _textColor, text);
        if (menuItemOption->state & QStyle::State_Selected)
        {
            painter->fillRect(rect, _elementColor);
            drawText(painter, rect, _textColor, text);
        }
        painter->restore();
    }
}
void CustomStyle::drawCustomFrame(const QStyleOption* option, QPainter* painter) const
{
    const QStyleOptionFrame* frameOption = qstyleoption_cast<const QStyleOptionFrame*>(option);
    if (frameOption && frameOption->state & QStyle::State_Enabled)
    {
        QRectF rect = frameOption->rect;

        painter->save();
        drawRoundedRectWithColor(painter, rect, _radius, _clickColor);

        painter->restore();
    }
}



void CustomStyle::drawCustomButton(const QStyleOption* option, QPainter* painter) const
{
    const QStyleOptionButton* buttonOption = qstyleoption_cast<const QStyleOptionButton*>(option);
    if (buttonOption && buttonOption->state & QStyle::State_Enabled)
    {
        QRectF rect = buttonOption->rect;
        QString text = buttonOption->text;
        QRectF shadowRect = rect.translated(-3, -3);
        QIcon icon=buttonOption->icon;
        QSize iconSize = buttonOption->iconSize;
        QRectF iconRect = QRectF(rect.topLeft(), iconSize).translated(2,2);

        painter->save();

        drawRoundedRectWithColor(painter, rect, _radius, _elementColor);
        drawRoundedRectWithColor(painter, shadowRect, _radius,_clickColor);
        drawText(painter, rect, _textColor, text,"center");
        drawIcon(icon, painter, iconRect);


        if (buttonOption->state & QStyle::State_MouseOver)
        {
            drawRoundedRectWithColor(painter, rect, _radius, _clickColor);
            drawRoundedRectWithColor(painter, shadowRect, _radius,_elementColor);
            drawText(painter, rect, _textColor, text,"center");
            drawIcon(icon, painter, iconRect);
        }


        painter->restore();
    }
}








void CustomStyle::drawRoundedRectWithColor(QPainter* painter, const QRectF& rect, qreal radius, const QColor& color)const
{
    QPainterPath path;
    path.addRoundedRect(rect, radius, radius);
    painter->setRenderHint(QPainter::Antialiasing);
    painter->fillPath(path, color);
}

void CustomStyle::drawText(QPainter* painter, const QRectF& rect, const QColor& textColor, const QString& text,const QString& Align)const
{
    painter->setPen(textColor);
    QFont font = painter->font();
    font.setBold(true);
    painter->setFont(font);
    QString newtext=text;
    newtext.replace("&","");
    if(Align=="center"){
        painter->drawText(rect, Qt::AlignCenter, newtext);
    }else if (Align=="right"){
        painter->drawText(rect, Qt::AlignRight, newtext);
    }else{
        painter->drawText(rect, Qt::AlignLeft, newtext);
    }
}

void CustomStyle::drawIcon(const QIcon& icon, QPainter* painter, const QRectF& iconRect)const
{
    if (!icon.isNull())
    {
        icon.paint(painter, iconRect.toRect());
    }
}


QList<QString> CustomStyle::getColors()
{
    QList<QString> colors;

    colors.append(_hoverColor);
    colors.append(_clickColor);
    colors.append(_backgroundColor);
    colors.append(_textColor);
    colors.append(_elementColor);

    return colors;
}




void CustomStyle::setTheme(Theme theme)
{
    _theme = theme;
    switch (theme) {
        case Theme::DARK:
            // Set the color for the dark theme

            _hoverColor="#7D57C1";
            _clickColor="#8C5EB3";
            _backgroundColor="#1D1E26";
            _textColor="#FFFFFF";
            _elementColor="#615492";
            break;

        case Theme::LIGHT:
            // Set the color for the light theme

            _hoverColor="#e9edc9";
            _clickColor="#faedcd";
            _backgroundColor="#fefae0";
            _textColor="#000000";
            _elementColor="#ccd5ae";
            break;
    }
}

