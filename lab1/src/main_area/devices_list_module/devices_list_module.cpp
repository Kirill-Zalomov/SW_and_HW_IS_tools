#include <iostream>


#include "main_area/devices_list_module/devices_list_module.hpp"


devices_list_module::devices_list_module()
: main_box_(Gtk::Orientation::VERTICAL),
  title_label_("Доступные устройства:"),
      devices_list_module_box_ (Gtk::Orientation::VERTICAL)
{
    configure_box();

    // TODO: Удалить добавление заранее заданных устройств (использовалось для теста)
    add_device(device("SanDisk", "1234-5678", "My Flash Drive"));
    add_device(device("Kingston", "8765-4321", "Backup Drive"));
}


void devices_list_module::add_device(const device& device)
{
    devices_.push_back(device);

    // Создаем кнопку для устройства
    Gtk::Button device_button;
    Gtk::Image button_icon { "icons/usb.png" };
    button_icon.set_pixel_size(64);

    auto button_label = Gtk::make_managed<Gtk::Label>(
        " Имя: " + device.get_name() +
        "\n Поставщик: " + device.get_vendor() +
        "\n UUID: " + device.get_uuid()
    );
    button_label->set_expand(true);
    button_label->set_halign(Gtk::Align::START);

    //Put them in a Box:
    auto hbox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 5);
    hbox->append(button_icon);
    hbox->append(*button_label);
    device_button.set_child(*hbox);
    device_button.set_size_request(270, -1);

    // Подключаем сигнал с захватом копии устройства
    device_button.signal_clicked().connect(
        [this, device]() { on_device_clicked(device); }
    );

    // Добавляем отступы и стиль
    device_button.set_margin_start(16);
    device_button.set_margin_bottom(16);
    device_button.set_halign(Gtk::Align::START);
    device_button.set_valign(Gtk::Align::START);

    devices_list_module_box_.append(device_button);
    device_buttons_.push_back(std::move(device_button));

    devices_list_module_box_.show();
}


void devices_list_module::delete_device(const Glib::ustring& uuid)
{
    for (auto it = devices_.begin(); it != devices_.end(); ++it)
    {
        if (it->get_uuid() == uuid)
        {
            size_t index = std::distance(devices_.begin(), it);
            devices_.erase(it);

            // Удаляем соответствующую кнопку
            if (index < device_buttons_.size())
            {
                devices_list_module_box_.remove(device_buttons_[index]);
                device_buttons_.erase(device_buttons_.begin() + index);
            }
            break;
        }
    }
}


Gtk::Box& devices_list_module::get_module_box()
{
    return main_box_;
}


void devices_list_module::configure_box()
{
    // Настраиваем заголовок - прижимаем к левому краю
    title_label_.set_halign(Gtk::Align::START);
    title_label_.set_valign(Gtk::Align::START);
    title_label_.set_margin_bottom(10);
    title_label_.set_margin_top(10);
    title_label_.set_margin_start(16);
    title_label_.set_hexpand(true);

    right_side_separator_.set_orientation(Gtk::Orientation::VERTICAL);

    // Настраиваем контейнер устройств
    devices_list_module_box_.set_halign(Gtk::Align::START);
    devices_list_module_box_.set_valign(Gtk::Align::START);
    devices_list_module_box_.set_hexpand(false);
    devices_list_module_box_.set_vexpand(true);
    devices_list_module_box_.set_spacing(5);

    // Настраиваем основной контейнер
    main_box_.set_halign(Gtk::Align::START);
    main_box_.set_valign(Gtk::Align::FILL);
    main_box_.set_orientation(Gtk::Orientation::HORIZONTAL);
    main_box_.set_hexpand(true);
    main_box_.set_vexpand(false);
    main_box_.set_spacing(10);
    main_box_.set_size_request(300, -1);

    // Добавляем элементы в основной контейнер
    devices_list_module_box_.append(title_label_);
    main_box_.append(devices_list_module_box_);
    main_box_.append(right_side_separator_);
}


void devices_list_module::on_device_clicked(const device& device)
{
    std::cout << "Выбрано устройство: " << device.get_name()
    << " (Vendor: " << device.get_vendor()
    << ", UUID: " << device.get_uuid() << ")" << std::endl;

    // TODO: Здесь можно добавить логику обработки выбора устройства
}
