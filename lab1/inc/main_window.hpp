#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP


#include <gtkmm/window.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <gtkmm/box.h>


#include "status_bar_module/status_bar_module.hpp"
#include "main_area/password_input_module/password_input_module.hpp"


class main_window : public Gtk::Window
{
    private: Gtk::Box main_container_;
    private: status_bar_module status_bar_module_;
    private: password_input_module password_input_module_;


    public: main_window();
};


#endif // MAIN_WINDOW_HPP

