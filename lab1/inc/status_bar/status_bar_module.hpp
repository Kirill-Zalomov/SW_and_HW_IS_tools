#ifndef STATUS_BAR_MODULE_HPP
#define STATUS_BAR_MODULE_HPP


#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <gtkmm/box.h>


#include "status_bar.hpp"
#include "../module.hpp"


class status_bar_module : public status_bar, public module
{
    private: Gtk::Box status_bar_box_;

    private: Gtk::Label status_bar_label_;
    private: Gtk::Label status_bar_content_;


    public: status_bar_module(const Glib::ustring& initial_content = "");
    public: void set_content(const Glib::ustring& new_content = "") override;
    public: Gtk::Box& get_module_box() override;

    private: void configure_box();
};


#endif // STATUS_BAR_MODULE_HPP
