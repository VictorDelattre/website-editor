#ifndef CUSTOMTEXTEDIT_HPP
#define CUSTOMTEXTEDIT_HPP
#pragma once

#include "libraries.hpp"

class CustomTextEdit : public QTextEdit
{
    Q_OBJECT

public:
    explicit CustomTextEdit(bool = false, QWidget* = nullptr);
    CustomTextEdit(CustomTextEdit const&) = delete;
    CustomTextEdit(CustomTextEdit &&) = delete;
    CustomTextEdit & operator=(CustomTextEdit const&) = delete;
    CustomTextEdit & operator=(CustomTextEdit &&) = delete;
    ~CustomTextEdit() = default;

    QString toHtml() const;
    void setHtml(QString const&);

    QString htmlTag() const;

    void contextMenuEvent(QContextMenuEvent *event) override;

private:
    bool _isTitle;
    uint _titleRank;

};

#endif
