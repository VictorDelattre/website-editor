#include "EditMenu/ElementBlock/ElementBlock.hpp"

#include "EditMenu/CustomTextEdit.hpp"
#include "EditMenu/ElementCanvas.hpp"

ElementBlock::ElementBlock(QString const& elementName, QString const& elementDescription, QString const& elementText, ElementCanvas *elementCanvas, QWidget *parent)
    : AbstractElementBlock(elementDescription, elementCanvas, parent)
    , _widget(nullptr)
    , _elementName(elementName)
    , _elementText(elementText)
{
    createElement(elementName, elementText);
}

QString ElementBlock::elementName() const
{
    return _elementName;
}

void ElementBlock::createElement(QString const& elementName, QString const& source)
{
    QString src(source);
    CustomTextEdit *textEdit;
    QLineEdit *lineEdit;
    QLabel *label;
    QString translatedText;
    QPixmap pixmap;
    QStringList tableList;
    QStringList intList;
    QTableWidget *table;
    QTableWidgetItem *item;
    QFont font;
    int nRows;
    int nCols;
    int listIndex;

    switch (_elementCanvas->textToElementType(elementName)) {
        case ElementType::PARAGRAPH:
            if (_elementText == "") _elementText = tr("Enter text");
            textEdit = new CustomTextEdit(false, this);
            textEdit->setHtml(_elementText);
            textEdit->setPlaceholderText(_elementText);
            connect(textEdit, &CustomTextEdit::textChanged, [this, textEdit]() {
                _elementText = textEdit->toHtml();
            });
            _widget = textEdit;
            break;
        case ElementType::TITLE:
            if (_elementText == "") _elementText = tr("Enter title");
            textEdit = new CustomTextEdit(true, this);
            textEdit->setHtml(_elementText);
            textEdit->setPlaceholderText(_elementText);
            connect(textEdit, &CustomTextEdit::textChanged, [this, textEdit]() {
                _elementText = textEdit->toHtml();
            });
            _widget = textEdit;
            break;
        case ElementType::INPUT:
            if (_elementText == "") _elementText = tr("Enter text");
//            _htmlCode = "<label for=\"id1\">" + translatedText + "</label><input id=\"id1\" type=\"text\" value=\"\" />";
            lineEdit = new QLineEdit(this);
            lineEdit->setPlaceholderText(_elementText);
            connect(lineEdit, &QLineEdit::textChanged, [this, lineEdit]() {
                _elementText = lineEdit->text();
            });
            _widget = lineEdit;
            break;
        case ElementType::IMAGE:
//            if (source == "") source = "../resources/zanzibar.jpg";
            _elementText = source;
//            _htmlCode = "<img src=\"" + source + "\" width=\"320\" height=\"240\"></img>";
            pixmap = QPixmap(source);
            label = new QLabel(this);
            label->setPixmap(pixmap);
            _widget = label;
            break;
        case ElementType::AUDIO:
//            if (source == "") source = "../resources/horse.mp3";
            _elementText = source;
//            _htmlCode = "<audio controls><source src=\"" + source + "\" type=\"audio/mpeg\"></audio>";
            pixmap = QPixmap(source);
            label = new QLabel(this);
            label->setPixmap(pixmap);
            _widget = label;
            _widget = nullptr;
            break;
        case ElementType::VIDEO:
//            if (source == "") source = "../resources/movie.mp4";
            _elementText = source;
//            _htmlCode = "<video width=\"320\" height=\"240\" controls=\"\"><source src=\"" + source + "\" type=\"video/mp4\"></source></video>";
            _widget = nullptr;
            break;
        case ElementType::TABLE:
            tableList = source.isEmpty() ? QStringList() << "4" << "4" : src.remove("\n;").split(';');
            tableList = QStringList() << "4,4";
            intList = tableList[0].split(',');
            nRows = intList[0].toInt();
            nCols = intList[1].toInt();
            table = new QTableWidget(nRows, nCols);
            listIndex = 1;

            for (int col(0); col < nCols; ++col) {
                item = new QTableWidgetItem(tableList.length() <= 2 ? tr("Enter Text") : tableList[listIndex++]);
                font = item->font();
                font.setBold(true);
                item->setFont(font);
                table->setItem(0, col, item);
            }

            for (int i(0); i < (nRows * nCols); ++i) {
                int row = i / nCols + 1;
                int col = i % nCols;
                item = new QTableWidgetItem(tableList.length() <= 2 ? tr("Enter Text") : tableList[listIndex++]);
                table->setItem(row, col, item);
            }

            table->verticalHeader()->setVisible(false);
            table->horizontalHeader()->setVisible(false);
            _widget = table;
            break;
        case ElementType::GROUP:
        case ElementType::CALENDAR:
//            break;
        case ElementType::NONE:
//        default:
            _widget = nullptr;
            break;
    }

    if (_widget != nullptr) {
        _widget->installEventFilter(this);
        _layout->addWidget(_widget);
    }
}

void ElementBlock::updateStyle(QString const& style)
{
    _elementStyle = style;

    CustomTextEdit *textEdit;
    QLineEdit *lineEdit;
    QTableWidget *tableWidget;

    if (_widget != nullptr) {
        switch (_elementCanvas->textToElementType(_elementName)) {
            case ElementType::PARAGRAPH:
            case ElementType::TITLE:
                textEdit = qobject_cast<CustomTextEdit*>(_widget);
                if (!_elementStyle.contains("flex")) textEdit->setStyleSheet(_elementStyle);
                break;
            case ElementType::INPUT:
                lineEdit = qobject_cast<QLineEdit*>(_widget);
                if (!_elementStyle.contains("flex")) lineEdit->setStyleSheet(_elementStyle);
                break;
            case ElementType::TABLE:
                tableWidget = qobject_cast<QTableWidget*>(_widget);
                if (!_elementStyle.contains("flex")) tableWidget->setStyleSheet(_elementStyle);
//            case ElementType::CALENDAR:
//    //            break;
//            case ElementType::NONE:
            default:
                break;
        }
    }
}

//void ElementBloc::createElement(QString elementName)
//{
//    if (elementName == "Paragraph" || elementName == "h1" || elementName == "h2" || elementName == "h3" || elementName == "h4" || elementName == "h5" || elementName == "h6" || elementName == "strong" || elementName == "em" || elementName == "u")
//    {
//        htmlCode = "<" + elementName + ">Enter text " + elementName + "</" + elementName + ">";
//        QTextEdit *textEdit = new QTextEdit(this);
//        textEdit->setHtml(htmlCode);
//        textEdit->setPlaceholderText("Enter text " + elementName);
//        layout->addWidget(textEdit);
//    }
//    else if (elementName == "a")
//    {
//        if (src == nullptr) src = "https://wiki.qt.io/Main";
//        htmlCode = "<div><a href=\"" + src + "\">Link</a></div>";
//        QTextEdit *textEdit = new QTextEdit(this);
//        textEdit->setHtml(htmlCode);
//        layout->addWidget(textEdit);
//    }
//    else if (elementName == "Text")
//    {
//        htmlCode = "<div><input type=\"text\"></input></div>";
//        QLineEdit *lineEdit = new QLineEdit(this);
//        lineEdit->setPlaceholderText(tr("Enter text"));
//        layout->addWidget(lineEdit);
//    }
//    else if (elementName == "Number")
//    {
//        htmlCode = "<div><input type=\"number\"></input></div>";
//        QDoubleSpinBox *spinBox = new QDoubleSpinBox(this);
//        spinBox->setValue(0);
//        spinBox->setMinimum(-1e16);
//        spinBox->setMaximum(1e16);
//        layout->addWidget(spinBox);
//    }
//    else if (elementName == "Password")
//    {
//        htmlCode = "<div><input type=\"password\"></input></div>";
//        QLineEdit *lineEdit = new QLineEdit(this);
//        lineEdit->setPlaceholderText(tr("Password..."));
//        lineEdit->setEchoMode(QLineEdit::Password);
//        layout->addWidget(lineEdit);
//    }
//    else if (elementName == "date")
//    {
//        htmlCode = "<div><input type=\"date\"></input></div>";
//        QDateEdit *lineEdit = new QDateEdit(this);
//        layout->addWidget(lineEdit);
//    }
//    else if (elementName == "email")
//    {
//        htmlCode = "<div><input type=\"email\"></input></div>";
//        QLineEdit *lineEdit = new QLineEdit(this);
//        lineEdit->setPlaceholderText(tr("Email..."));
//        layout->addWidget(lineEdit);
//    }
//    else if (elementName == "tel")
//    {
//        htmlCode = "<div><input type=\"tel\"></input></div>";
//        QLineEdit *lineEdit = new QLineEdit(this);
//        lineEdit->setPlaceholderText(tr("Tel..."));
//        layout->addWidget(lineEdit);
//    }
//    else if (elementName == "file")
//    {
//        QHBoxLayout *fileInputLayout = new QHBoxLayout;
//        htmlCode = "<div><input type=\"file\"></input></div>";
//        QPushButton *fileButton = new QPushButton(tr("Browse..."),this);
//        QLabel *label = new QLabel(tr("No file selected."));
//        layout->addLayout(fileInputLayout);
//        fileInputLayout->addWidget(fileButton);
//        fileInputLayout->addWidget(label);
//    }
//    else if (elementName == "search")
//    {
//        htmlCode = "<div><input type=\"search\"></input></div>";
//        QLineEdit *lineEdit = new QLineEdit(this);
//        lineEdit->setClearButtonEnabled(true);
//        lineEdit->setPlaceholderText(tr("Search..."));
//        layout->addWidget(lineEdit);
//    }
//    else if (elementName == "checkbox")
//    {
//        htmlCode = "<div><input type=\"checkbox\"></input></div>";
//        QCheckBox *checkBox = new QCheckBox("",this);
//        layout->addWidget(checkBox);
//    }
//    else if (elementName == "Button")
//    {
//        htmlCode = "<div><input type=\"button\"></input></div>";
//        QPushButton *bButton = new QPushButton(this);
//        layout->addWidget(bButton);
//    }
//    else if (elementName == "radio")
//    {
//        htmlCode = "<div><input type=\"radio\"></input></div>";
//        QRadioButton *radioButton = new QRadioButton(this);
//        layout->addWidget(radioButton);
//    }
//    else if (elementName == "submit")
//    {
//        htmlCode = "<div><input type=\"submit\"></input></div>";
//        QPushButton *submitButton = new QPushButton(tr("Submit"),this);
//        layout->addWidget(submitButton);
//    }
//    else if (elementName == "reset")
//    {
//        htmlCode = "<div><input type=\"reset\"></input></div>";
//        QPushButton *resetButton = new QPushButton(tr("Reset"),this);
//        layout->addWidget(resetButton);
//    }
//    else if (elementName == "img")
//    {
//        if (src == nullptr) src = "../resources/zanzibar.jpg";
//        htmlCode = "<div><img src=\"" + src + "\" width=\"320\" height=\"240\"></img></div>";
//        QPixmap pixmap(src);
//        QLabel* label = new QLabel;
//        label->setPixmap(pixmap);
//        layout->addWidget(label);
//    }
//    else if (elementName == "imgtxt")
//    {
//        if (src == nullptr) src = "../resources/zanzibar.jpg";
//        htmlCode = "<div><img src=\"" + src + "\" width=\"320\" height=\"240\"></img></div>";
//        QPixmap pixmap(src);
//        QLabel* label = new QLabel;
//        label->setPixmap(pixmap);
//        layout->addWidget(label);
//    }
//    else if (elementName == "video")
//    {
//        if (src == nullptr) src = "../resources/movie.mp4";
//        htmlCode = "<div><video width=\"320\" height=\"240\" controls><source src=\"" + src + "\" type=\"video/mp4\"></video>";
////        QMediaPlayer *player = new QMediaPlayer;
////        QMediaPlaylist *playlist = new QMediaPlaylist(player);
////        playlist->addMedia(QUrl(src));
////        QVideoWidget *videoWidget = new QVideoWidget;
////        player->setVideoOutput(videoWidget);
////        videoWidget->show();
////        playlist->setCurrentIndex(1);
////        player->play();
//    }
//    else if (elementName == "audio")
//    {
//        if (src == nullptr) src = "../resources/horse.mp3";
//        htmlCode = "<div><audio controls><source src=\"" + src + "\" type=\"audio/mpeg\"></audio>";
//    }
//    else if (elementName == "table")
//    {

//    }
//    else if (elementName == "calendar")
//    {

//    }
//}

QStringList ElementBlock::generateHTMLCode() const
{
    QString elementStyle(_elementStyle == "" ? "" : " style=\"" + _elementStyle + "\"");
    QStringList list;

    CustomTextEdit *textEdit;
    QTableWidget *tableWidget;
    QString elementTag;

    int nRows;
    int nCols;

    // stocker elementype directement au lieu d'elementname? ou garder name pour interpreter le input type!!
    switch (_elementCanvas->textToElementType(_elementName)) {
        case ElementType::PARAGRAPH:
        case ElementType::TITLE:
            textEdit = qobject_cast<CustomTextEdit*>(_widget);
            elementTag = textEdit->htmlTag();
            list.append("<" + elementTag + " id=\"" + _elementID + "\"" + elementStyle + ">" + _elementText + "</" + elementTag + ">");
            break;
        case ElementType::INPUT:
            // gerer les different types d'input
            list.append("<label for=\"" + _elementID + "\"" + elementStyle + ">" + _elementText + "</label><input id=\"" + _elementID + "\" type=\"" + _elementName + "\" value=\"\" />");
            break;
        case ElementType::IMAGE:
            // envoyer du 64bits au lieu de la source quand c'est la fonction locale et pas d'export
            list.append("<img id=\"" + _elementID + "\" src=\"" + _elementText + "\" width=\"320\" height=\"240\"></img>");
            break;
        case ElementType::AUDIO:
            // stocker le type ou le retrouver via l'extension du fichier et une fonction?
            list.append("<audio id=\"" + _elementID + "\" controls=\"\"><source src=\"" + _elementText + "\" type=\"audio/mpeg\" /></audio>");
            break;
        case ElementType::VIDEO:
            // stocker le type ou le retrouver via l'extension du fichier et une fonction?
            list.append("<video id=\"" + _elementID + "\" width=\"320\" height=\"240\" controls=\"\"><source src=\"" + _elementText + "\" type=\"video/mp4\" /></video>");
            break;
        case ElementType::TABLE:
            tableWidget = qobject_cast<QTableWidget*>(_widget);
            nRows = tableWidget->rowCount();
            nCols = tableWidget->columnCount();

            list.append("<table border=\"1\"" + elementStyle + ">");
            list.append("<tr>");
            for (int col = 0; col < nCols; col++)
            {
                list.append("<th>" + tableWidget->item(0, col)->text() + "</th>");
            }
            list.append("</tr>");
            for (int row = 1; row < nRows; row++)
            {
                list.append("<tr>");

                for (int col = 0; col < nCols; col++)
                {
                    list.append("<td>" + tableWidget->item(row, col)->text() + "</td>");
                }
                list.append("</tr>");
            }
            list.append("</table>");
            break;
        case ElementType::GROUP:
        case ElementType::CALENDAR:
            break;
        case ElementType::NONE:
            break;
    }

    return list;
}
