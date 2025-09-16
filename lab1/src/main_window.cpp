#include "main_window.hpp"
#include <iostream>


main_window::main_window()
{
    set_title("Лабораторная работа №1");
    set_default_size(720, 480);
    set_size_request(720, 480);

    main_container_.set_expand(true);
    main_container_.set_halign(Gtk::Align::FILL);
    main_container_.set_valign(Gtk::Align::FILL);
    main_container_.set_orientation(Gtk::Orientation::VERTICAL);

    status_bar_ = status_bar_module("Приложение запущено.");
    main_container_.append(status_bar_.get_module_box());

    set_child(main_container_);
}
