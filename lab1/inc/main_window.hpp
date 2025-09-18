#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP


#include <gtkmm/window.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <gtkmm/box.h>
#include <memory>


#include "module.hpp"
#include "status_bar_module/status_bar_module.hpp"
#include "main_area/password_input_module/password_input_module.hpp"
#include "main_area/control_module/control_module.hpp"
#include "main_area/devices_list_module/devices_list_module.hpp"
#include "main_area/file_viewer_module/file_viewer_module.hpp"


class main_window : public Gtk::Window
{
    private: Gtk::Box main_container_;
    private: Gtk::Box working_area_container_;
    private: Gtk::Box file_area_container_;
    private: std::unique_ptr<module> status_bar_module_;
    private: std::unique_ptr<module> password_input_module_;
    private: std::unique_ptr<module> control_module_;
    private: std::unique_ptr<module> devices_list_module_;
    private: std::unique_ptr<module> file_viewer_module_;


    public: main_window();
};


#endif // MAIN_WINDOW_HPP

