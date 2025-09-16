#include "main_area/devices_list_module/device.hpp"


device::device(const Glib::ustring& vendor, const Glib::ustring& uuid, const Glib::ustring& name)
: vendor_(vendor),
  uuid_(uuid),
  name_(name) {}


Glib::ustring device::get_vendor() const {
    return vendor_;
}


Glib::ustring device::get_uuid() const {
    return uuid_;
}


Glib::ustring device::get_name() const {
    return name_;
}


void device::set_vendor(const Glib::ustring& vendor) {
    vendor_ = vendor;
}


void device::set_uuid(const Glib::ustring& uuid) {
    uuid_ = uuid;
}


void device::set_name(const Glib::ustring& name) {
    name_ = name;
}
