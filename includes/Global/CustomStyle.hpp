#ifndef CUSTOMSTYLE_HPP
#define CUSTOMSTYLE_HPP
#pragma once

#include "libraries.hpp"


#include "MainWindow.hpp"
#include "ElementPreview.hpp"
#include <QProxyStyle>
#include <QPainterPath>
class CustomStyle : public QProxyStyle
{
    Q_OBJECT

public:
    CustomStyle(QStyle *style= nullptr);
    CustomStyle(CustomStyle const&) = delete;
    CustomStyle(CustomStyle &&) = delete;
    CustomStyle & operator=(CustomStyle const&) = delete;
    CustomStyle & operator=(CustomStyle &&) = delete;
    ~CustomStyle() = default;

    // Implement the necessary functions from QStyle ...
    void drawControl(ControlElement, const QStyleOption*, QPainter*, const QWidget * = nullptr) const override;

    QString getstylesheet();
    QList<QString> getColors();
    void setTheme(Theme);


private:
    void drawCustomButton(const QStyleOption* option, QPainter* painter) const;
    void drawCustomDockWidget(const QStyleOption* option, QPainter* painter)const;
    void drawCustomMenu(const QStyleOption* option, QPainter* painter)const;
    void drawCustomFrame(const QStyleOption* option, QPainter* painter)const;


    void drawRoundedRectWithColor(QPainter* painter, const QRectF& rect, qreal radius, const QColor& color)const;
    void drawText(QPainter* painter, const QRectF& rect, const QColor& textColor, const QString& text, const QString &Align="left")const;
    void drawIcon(const QIcon& icon, QPainter* painter, const QRectF& iconRect)const;

private:

    QString _hoverColor;
    QString _clickColor;
    QString _backgroundColor;
    QString _textColor;
    QString _elementColor;


    qreal _radius;




    Theme _theme;

};

#endif
