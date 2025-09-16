#pragma once


#include <glibmm/ustring.h>


class password_input
{
    public: virtual ~password_input() = default;

    public: virtual void set_password_visibility(bool is_visible) = 0;
    public: virtual bool get_password_visibility() = 0;
    public: virtual Glib::ustring get_password() = 0;
};
