#ifndef ELEMENTPREVIEW_HPP
#define ELEMENTPREVIEW_HPP
#pragma once

#include "libraries.hpp"

class ElementPreview : public QFrame
{
    Q_OBJECT

public:
    explicit ElementPreview(QString const&, QString const&, QString const&, QWidget* = nullptr);
    explicit ElementPreview(QString const&, QString const&, QString const&, QPixmap const&, QWidget* = nullptr);
    ElementPreview(ElementPreview const&) = delete;
    ElementPreview(ElementPreview &&) = delete;
    ElementPreview & operator=(ElementPreview const&) = delete;
    ElementPreview & operator=(ElementPreview &&) = delete;
    ~ElementPreview() = default;

    void enterEvent(QEvent*) override;
    void leaveEvent(QEvent*) override;
    void mousePressEvent(QMouseEvent*) override;

public slots:
    void updateStyle();

signals:
    void hoveredIn(QString const&);
    void hoveredOut();
    void pressed(QString const&, QString const&, QString const& = "");

private:
    QLabel *_titleLabel;

    QString _hoverColor;
    QString _clickColor;
    QString _backgroundColor;
    QString _textColor;
    QString _elementColor;

    QString _title;
    QString _titleID;
    QString _description;

};

#endif
