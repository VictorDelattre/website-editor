#include "EditMenu/CustomTextEdit.hpp"

CustomTextEdit::CustomTextEdit(bool isTitle, QWidget *parent)
    : QTextEdit(parent)
    , _isTitle(isTitle)
    , _titleRank(3)
{
    setMinimumSize(size());
}

QString CustomTextEdit::toHtml() const
{
    if (_isTitle) {
        QString rank("h" + QString::number(_titleRank));
        QString text(QTextEdit::toPlainText());
        // ca c'est pour enlever la balise <h1> avant de l'envoyer t'en préoccupes pas
        text.remove("<" + rank + ">");
        text.remove("</" + rank + ">");

        // peut-etre faire un truc style return text+modifiedText (ca marche pas mais t'as l'idée)
        return text;
    }

    return QTextEdit::toPlainText();
}

void CustomTextEdit::setHtml(QString const& html)
{
    if (_isTitle) {
        QString rank("h" + QString::number(_titleRank));
        QString newHtml("<" + rank + ">" + html + "</" + rank + ">");
        QTextEdit::setHtml(newHtml);
        return;
    }

    QTextEdit::setHtml(html);
}

QString CustomTextEdit::htmlTag() const
{
    if (_isTitle) return "h" + QString::number(_titleRank);
    return "p";
}

void CustomTextEdit::contextMenuEvent(QContextMenuEvent *event)
{
    QMenu *menu = createStandardContextMenu();
    QAction *action1 = new QAction("Bold",this);
    QAction *action2 = new QAction("Italic",this);
    QAction *action3 = new QAction("Underline",this);
    QAction *action4 = new QAction("Hyperlink",this);
    menu->addSeparator();
    menu->addAction(action1);
    menu->addAction(action2);
    menu->addAction(action3);
    menu->addAction(action4);

    QAction *selectedAction = menu->exec(event->globalPos());

//    QMenu menu(this);
//    QAction *action1 = menu.addAction("Bold");
//    QAction *action2 = menu.addAction("Italic");
//    QAction *action3 = menu.addAction("Underline");
//    QAction *action4 = menu.addAction("Hyperlink");

//    QAction *selectedAction = menu.exec(event->globalPos());

    if (selectedAction == action1)
    {
        QTextCursor cursor = textCursor();
        QString text = cursor.selectedText();
        QString modifiedText = "<strong>" + text + "</strong>";
        cursor.insertHtml(modifiedText);
    }
    if (selectedAction == action2)
    {
        QTextCursor cursor = textCursor();
        QString text = cursor.selectedText();
        QString modifiedText = "<em>" + text + "</em>";
        cursor.insertHtml(modifiedText);
    }
    if (selectedAction == action3)
    {
        QTextCursor cursor = textCursor();
        QString text = cursor.selectedText();
        QString modifiedText = "<u>" + text + "</u>";
        cursor.insertHtml(modifiedText);
    }
    if (selectedAction == action4)
    {
        QTextCursor cursor = textCursor();

        // Stocker text dans la classe?
        QString text = cursor.selectedText();

        // Stocker modifiedText dans la classe?
        // un truc style modifiedText = "<a href=\"https://wiki.qt.io/Main\">" + text + "</a>" si <a> n'est pas déjà dans text pour appliquer plusieurs balises
        QString modifiedText = "<a href=\"https://wiki.qt.io/Main\">" + text + "</a>";
        cursor.insertHtml(modifiedText);
    }
//    qDebug() << toHtml();
}
