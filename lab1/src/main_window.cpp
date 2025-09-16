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

    status_bar_module_ = std::make_unique<status_bar_module>("Приложение запущено.");
    main_container_.append(status_bar_module_->get_module_box());

    password_input_module_ = std::make_unique<password_input_module>();
    main_container_.append(password_input_module_->get_module_box());

    control_module_ = std::make_unique<control_module>();
    main_container_.append(control_module_->get_module_box());

    devices_list_module_ = std::make_unique<devices_list_module>();
    main_container_.append(devices_list_module_->get_module_box());

    set_child(main_container_);
}
