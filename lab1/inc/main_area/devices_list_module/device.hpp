#pragma once


#include <glibmm/ustring.h>


class device {
public:
    device(const Glib::ustring& vendor = "",
           const Glib::ustring& uuid = "",
           const Glib::ustring& name = "");

    Glib::ustring get_vendor() const;
    Glib::ustring get_uuid() const;
    Glib::ustring get_name() const;

    void set_vendor(const Glib::ustring& vendor);
    void set_uuid(const Glib::ustring& uuid);
    void set_name(const Glib::ustring& name);

private:
    Glib::ustring vendor_;
    Glib::ustring uuid_;
    Glib::ustring name_;
};


