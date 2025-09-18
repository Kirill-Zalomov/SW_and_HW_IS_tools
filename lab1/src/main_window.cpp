#include "main_window.hpp"
#include <iostream>


main_window::main_window()
{
    set_title("Лабораторная работа №1");
    set_default_size(1100, 720);
    set_size_request(1100, 720);
    set_resizable(false);

    // Главный контейнер
    main_container_.set_orientation(Gtk::Orientation::VERTICAL);
    main_container_.set_hexpand(true);
    main_container_.set_vexpand(true);

    // Рабочая область (горизонтальная)
    working_area_container_.set_orientation(Gtk::Orientation::HORIZONTAL);
    working_area_container_.set_hexpand(true);
    working_area_container_.set_vexpand(true);
    main_container_.append(working_area_container_);

    // Статус бар
    status_bar_module_ = std::make_unique<status_bar_module>("Приложение запущено.");
    main_container_.append(status_bar_module_->get_module_box());

    // Левая панель с устройствами (НЕ расширяется по горизонтали)
    devices_list_module_ = std::make_unique<devices_list_module>();
    working_area_container_.append(devices_list_module_->get_module_box());

    // Правая область (должна расширяться)
    file_area_container_.set_orientation(Gtk::Orientation::VERTICAL);
    file_area_container_.set_hexpand(true);  // ВАЖНО: расширяется по горизонтали
    file_area_container_.set_vexpand(true);
    working_area_container_.append(file_area_container_);

    // Модули внутри правой области
    password_input_module_ = std::make_unique<password_input_module>();
    file_area_container_.append(password_input_module_->get_module_box());

    control_module_ = std::make_unique<control_module>();
    file_area_container_.append(control_module_->get_module_box());

    Gtk::Separator separator;
    separator.set_orientation(Gtk::Orientation::HORIZONTAL);
    separator.set_margin_top(8);
    file_area_container_.append(separator);

    file_viewer_module_ = std::make_unique<file_viewer_module>();
    file_viewer_module_->get_module_box().set_hexpand(true);
    file_viewer_module_->get_module_box().set_vexpand(true);
    file_area_container_.append(file_viewer_module_->get_module_box());


    set_child(main_container_);
}
