#ifndef EDITMENUBAR_HPP
#define EDITMENUBAR_HPP
#pragma once

#include "libraries.hpp"

#include "Global/CustomMenuBar.hpp"

class WebsiteEditor;
class MainWindow;

class EditMenuBar : public CustomMenuBar
{
    Q_OBJECT

public:
    explicit EditMenuBar(WebsiteEditor*, MainWindow*);
    EditMenuBar(EditMenuBar const&) = delete;
    EditMenuBar(EditMenuBar &&) = delete;
    EditMenuBar & operator=(EditMenuBar const&) = delete;
    EditMenuBar & operator=(EditMenuBar &&) = delete;
    ~EditMenuBar() = default;

private:
    WebsiteEditor *_websiteEditor;
    MainWindow *_mainWindow;

};

#endif
