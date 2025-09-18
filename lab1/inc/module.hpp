#pragma once


#include <gtkmm/box.h>


class module
{
    public: virtual ~module() = default;
    public: virtual Gtk::Box& get_module_box() = 0;
    private: virtual void configure_box() = 0;
};
