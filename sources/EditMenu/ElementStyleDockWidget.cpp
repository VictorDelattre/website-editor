#include "EditMenu/ElementStyleDockWidget.hpp"

/*!
 * \class ElementStyleDockWidget
 * \brief The ElementStyleDockWidget class represents a dock widget for editing element styles.
 *
 * The ElementStyleDockWidget class provides a dock widget that allows the user to edit
 * various styles of an element. It contains options for customizing background color,
 * text color, font, font size, text alignment, and more.
 */

/*!
 * Constructs an ElementStyleDockWidget object with the given \p parent.
 *
 * \param parent The parent widget.
 */
ElementStyleDockWidget::ElementStyleDockWidget(QWidget *parent)
    : QDockWidget(tr("Style"), parent)
    , _frame(new QFrame(this))
    , _advancedOptionsWidget(new QWidget(_frame))
{
    setupAdvancedForm();
    setupMainForm();

    setWidget(_frame);
    setMinimumSize(_frame->sizeHint());
    setFixedWidth(_frame->sizeHint().width());
    setAllowedAreas(Qt::RightDockWidgetArea);
}

/*!
 * Shows or hides the advanced options widget.
 */
void ElementStyleDockWidget::showAdvancedOptions()
{
    bool visibility(_advancedOptionsWidget->isVisible());
    _advancedOptionsWidget->setVisible(!visibility);
}

/*!
 * Sets up the advanced options form within the advanced options widget.
 */
void ElementStyleDockWidget::setupAdvancedForm()
{
    QFormLayout *advancedOptionsLayout(new QFormLayout(_advancedOptionsWidget));

    QTextEdit *customStyleTextEdit(new QTextEdit(_frame));
    connect(customStyleTextEdit, &QTextEdit::textChanged, [this, customStyleTextEdit]() {
        QString newStyle(customStyleTextEdit->toPlainText());

        if (_style.isEmpty()) newStyle.push_front(" ");
        _style += newStyle;
    });
    advancedOptionsLayout->addRow(tr("Style:"), customStyleTextEdit);

    _advancedOptionsWidget->setLayout(advancedOptionsLayout);
    _advancedOptionsWidget->setVisible(false);
}

/*!
 * Sets up the main form within the dock widget for editing element styles.
 */
void ElementStyleDockWidget::setupMainForm()
{
    QFormLayout *mainLayout(new QFormLayout(_frame));

    QHBoxLayout *subLayout(nullptr);
    QLineEdit *lineEdit(nullptr);
    QPushButton *pushButton(nullptr);

    // Create and add UI elements for background color customization
    {
        subLayout = new QHBoxLayout();

        lineEdit = new QLineEdit(_frame);
        connect(lineEdit, &QLineEdit::textChanged, [this, lineEdit]() {
            const QString backgroundColorKey("background-color:");
            const QString newColor(lineEdit->text());

            int backgroundColorIndex(_style.indexOf(backgroundColorKey));
            if (backgroundColorIndex != -1) {
                int endIndex(_style.indexOf(';', backgroundColorIndex));
                if (endIndex == -1) endIndex = _style.length() - 1;

                _style.replace(backgroundColorIndex + backgroundColorKey.length(), endIndex - backgroundColorIndex - backgroundColorKey.length(), newColor);
            } else {
                _style += backgroundColorKey + newColor + ";";
            }
        });
        subLayout->addWidget(lineEdit);

        pushButton = new QPushButton(tr("Palette"), _frame);
        connect(pushButton, &QPushButton::clicked, [this, lineEdit]() {
            QColor color(QColorDialog::getColor(Qt::white, _frame, tr("Choose color")));
            if (color.isValid()) lineEdit->setText(color.name());
        });
        subLayout->addWidget(pushButton);

        mainLayout->addRow(tr("Background color:"), subLayout);
    }

    // Create and add UI elements for text color customization
    {
        subLayout = new QHBoxLayout();

        lineEdit = new QLineEdit(_frame);
        connect(lineEdit, &QLineEdit::textChanged, [this, lineEdit]() {
            const QString backgroundColorKey("background-color:");
            const QString textColorKey("color:");
            const QString newColor(lineEdit->text());

            int backgroundColorIndex(_style.indexOf(backgroundColorKey));
            if (backgroundColorIndex != -1) {
                int endIndex(_style.indexOf(';', backgroundColorIndex));
                if (endIndex == -1) endIndex = _style.length() - 1;

                QString backgroundColorString = _style.mid(backgroundColorIndex, endIndex - backgroundColorIndex + 1);
                _style.replace(backgroundColorString, "");
                int colorIndex(_style.indexOf(textColorKey));

                if (colorIndex != -1) {
                    int endIndex(_style.indexOf(';', colorIndex));
                    if (endIndex == -1) endIndex = _style.length() - 1;

                    _style.replace(colorIndex + textColorKey.length(), endIndex - colorIndex - textColorKey.length(), newColor);
                    _style += " " + backgroundColorString;
                } else {
                    _style += textColorKey + newColor + ";" + backgroundColorString;
                }
            } else {
                int colorIndex(_style.indexOf(textColorKey));
                if (colorIndex != -1) {
                    int endIndex(_style.indexOf(';', colorIndex));
                    if (endIndex == -1) endIndex = _style.length() - 1;

                    _style.replace(colorIndex + textColorKey.length(), endIndex - colorIndex - textColorKey.length(), newColor);
                } else {
                    _style += textColorKey + newColor + ";";
                }
            }
        });
        subLayout->addWidget(lineEdit);

        pushButton = new QPushButton(tr("Palette"), _frame);
        connect(pushButton, &QPushButton::clicked, [this, lineEdit]() {
            QColor color(QColorDialog::getColor(Qt::white, _frame, tr("Choose color")));
            if (color.isValid()) lineEdit->setText(color.name());
        });
        subLayout->addWidget(pushButton);

        mainLayout->addRow(tr("Text color:"), subLayout);
    }

    // Create and add UI elements for font, font size, and text alignment
    {
        lineEdit = new QLineEdit(_frame);
        connect(lineEdit, &QLineEdit::textChanged, [this, lineEdit]() {
            const QString fontFamilyKey("font-family:");
            const QString newFontFamily(lineEdit->text());

            int colorIndex(_style.indexOf(fontFamilyKey));
            if (colorIndex != -1) {
                int endIndex(_style.indexOf(';', colorIndex));
                if (endIndex == -1) endIndex = _style.length() - 1;

                _style.replace(colorIndex + fontFamilyKey.length(), endIndex - colorIndex - fontFamilyKey.length(), newFontFamily);
            } else {
                _style += fontFamilyKey + newFontFamily + ";";
            }
        });
        mainLayout->addRow(tr("Font:"), lineEdit);

        lineEdit = new QLineEdit(_frame);
        connect(lineEdit, &QLineEdit::textChanged, [this, lineEdit]() {
            const QString fontSizeKey("font-size:");
            const QString newFontSize(lineEdit->text() + "px");

            int colorIndex(_style.indexOf(fontSizeKey));
            if (colorIndex != -1) {
                int endIndex(_style.indexOf(';', colorIndex));
                if (endIndex == -1) endIndex = _style.length() - 1;

                _style.replace(colorIndex + fontSizeKey.length(), endIndex - colorIndex - fontSizeKey.length(), newFontSize);
            } else {
                _style += fontSizeKey + newFontSize + ";";
            }
        });
        mainLayout->addRow(tr("Font size:"), lineEdit);
    }

    // Create and add UI elements for text alignment
    {
        subLayout = new QHBoxLayout();

        auto createButton([this, &pushButton](QString const& buttonText, QString const& newTextAlign) {
            pushButton = new QPushButton(buttonText, _frame);
            connect(pushButton, &QPushButton::pressed, [this, newTextAlign]() {
                const QString textAlignKey("text-align:");

                int alignIndex(_style.indexOf(textAlignKey));
                if (alignIndex != -1) {
                    int endIndex(_style.indexOf(';', alignIndex));
                    if (endIndex == -1) endIndex = _style.length() - 1;

                    _style.replace(alignIndex + textAlignKey.length(), endIndex - alignIndex - textAlignKey.length(), newTextAlign);
                } else {
                    _style += textAlignKey + newTextAlign + ";";
                }
            });

            return pushButton;
        });

        subLayout->addStretch();
        subLayout->addWidget(createButton(tr("Left"), "left"));
        subLayout->addWidget(createButton(tr("Center"), "center"));
        subLayout->addWidget(createButton(tr("Right"), "right"));
        subLayout->addStretch();

        mainLayout->addRow(tr("Text alignment:"), subLayout);
    }

    // Add advanced options, apply button, and set the layout
    {
        pushButton = new QPushButton(tr("Advanced options"), _frame);
        connect(pushButton, &QPushButton::pressed, this, &ElementStyleDockWidget::showAdvancedOptions);
        mainLayout->addWidget(pushButton);

        mainLayout->addWidget(_advancedOptionsWidget);

        pushButton = new QPushButton(tr("Apply"), _frame);
        connect(pushButton, &QPushButton::pressed, [this]() {
            emit changeStyle(_style);
        });
        mainLayout->addWidget(pushButton);
    }

    _frame->setLayout(mainLayout);
}
