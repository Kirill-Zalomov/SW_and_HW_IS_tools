#pragma once


#include <glibmm/ustring.h>


#include "device.hpp"


class devices_list
{
    public: virtual ~devices_list() = default;
    public: virtual void add_device(const device& device) = 0;
    public: virtual void delete_device(const Glib::ustring& uuid) = 0;
};
