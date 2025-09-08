#include "EditMenu/ElementBlock/BorderWidget.hpp"

/*!
 * \class BorderWidget
 * \brief The BorderWidget class represents a custom widget with border styling.
 *
 * The BorderWidget class is a subclass of QFrame and provides a custom widget with
 * rounded border and background color. It contains two buttons, an up arrow button
 * and a down arrow button, aligned horizontally in a QHBoxLayout.
 */

/*!
 * Constructs a BorderWidget object with the given \p parent.
 *
 * \param parent The parent widget.
 */
BorderWidget::BorderWidget(bool isHorizontal, QWidget *parent)
    : QFrame(parent)
{
    QString upArrowSource(":/resources/icons/Button/up_arrow.png");
    QString downArrowSource(":/resources/icons/Button/down_arrow.png");
    if (isHorizontal) {
        upArrowSource = ":/resources/icons/Button/left_arrow.png";
        downArrowSource = ":/resources/icons/Button/right_arrow.png";
    }
    // utiliser un seul QPush et le reaffecter à chaque fois?
    QHBoxLayout *mainLayout(new QHBoxLayout(this));

    QIcon boldIcon(":/resources/icons/Text/Bold.png");
    QPushButton *boldButton(new QPushButton(boldIcon, "", this));
    boldButton->setFixedSize(24, 24);
    boldButton->setIconSize(QSize(16, 16));
    connect(boldButton, &QPushButton::pressed, [this]() {
        emit boldPressed();
    });
    mainLayout->addWidget(boldButton);

    QIcon italicIcon(":/resources/icons/Text/Italic.png");
    QPushButton *italicButton(new QPushButton(italicIcon, "", this));
    italicButton->setFixedSize(24, 24);
    italicButton->setIconSize(QSize(16, 16));
    connect(italicButton, &QPushButton::pressed, [this]() {
        emit italicPressed();
    });
    mainLayout->addWidget(italicButton);

    QIcon underlineIcon(":/resources/icons/Text/Underline.png");
    QPushButton *underlineButton(new QPushButton(underlineIcon, "", this));
    underlineButton->setFixedSize(24, 24);
    underlineButton->setIconSize(QSize(16, 16));
    connect(underlineButton, &QPushButton::pressed, [this]() {
        emit underlinePressed();
    });
    mainLayout->addWidget(underlineButton);

    QIcon hyperlinkIcon(":/resources/icons/Text/Hyperlink.png");
    QPushButton *hyperlinkButton(new QPushButton(hyperlinkIcon, "", this));
    hyperlinkButton->setFixedSize(24, 24);
    hyperlinkButton->setIconSize(QSize(16, 16));
    connect(hyperlinkButton, &QPushButton::pressed, [this]() {
        emit hyperlinkPressed();
    });
    mainLayout->addWidget(hyperlinkButton);

    mainLayout->addStretch();

    QIcon upArrowIcon(upArrowSource);
    QPushButton *upArrowButton(new QPushButton(upArrowIcon, "", this));
    upArrowButton->setFixedSize(24, 24);
    upArrowButton->setIconSize(QSize(16, 16));
    connect(upArrowButton, &QPushButton::pressed, [this]() {
        emit upArrowPressed();
    });
    mainLayout->addWidget(upArrowButton);

    QIcon downArrowIcon(downArrowSource);
    QPushButton *downArrowButton(new QPushButton(downArrowIcon, "", this));
    downArrowButton->setFixedSize(24, 24);
    downArrowButton->setIconSize(QSize(16, 16));
    connect(downArrowButton, &QPushButton::pressed, [this]() {
        emit downArrowPressed();
    });
    mainLayout->addWidget(downArrowButton);

    QIcon binIcon(":/resources/icons/Button/bin.png");
    QPushButton *binButton(new QPushButton(binIcon, "", this));
    binButton->setFixedSize(24, 24);
    binButton->setIconSize(QSize(20, 20));
    connect(binButton, &QPushButton::pressed, [this]() {
        emit binPressed();
    });
    mainLayout->addWidget(binButton);

    setLayout(mainLayout);
}

void BorderWidget::setVisible(bool visible)
{
    if (!visible) emit notVisible();

    QWidget::setVisible(visible);
}
