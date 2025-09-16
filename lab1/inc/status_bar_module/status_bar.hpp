#ifndef STATUS_BAR_HPP
#define STATUS_BAR_HPP


#include <glibmm/ustring.h>


class status_bar
{
    public: virtual ~status_bar() = default;
    public: virtual void set_content(const Glib::ustring& new_content = "") = 0;
};


#endif // STATUS_BAR_HPP
