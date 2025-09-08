#ifndef EXPANDER_HPP
#define EXPANDER_HPP
#pragma once

#include "libraries.hpp"

class Expander : public QPushButton
{
    Q_OBJECT

public:
    explicit Expander(QString const&, uint, QTreeWidget*);
    explicit Expander(QString const&, uint, QTreeWidgetItem*, QTreeWidget*);
    Expander(Expander const&) = delete;
    Expander(Expander &&) = delete;
    Expander & operator=(Expander const&) = delete;
    Expander & operator=(Expander &&) = delete;
    ~Expander() = default;

    void addWidget(QWidget*);

private slots:
    void onPressed();
    void rotateIcon();

private:
    QTreeWidgetItem *_treeWidgetItem;
    QGridLayout *_frameLayout;
    QIcon _normalIcon;
    QIcon _rotatedIcon;

    uint _maxCol;

};

#endif
