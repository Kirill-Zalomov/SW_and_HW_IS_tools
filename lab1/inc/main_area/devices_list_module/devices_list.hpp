#ifndef DEVICES_LIST_HPP
#define DEVICES_LIST_HPP


class devices_list
{
    public: virtual ~devices_list() = default;
    public: virtual void add_device() = 0;
    public: virtual void delete_device() = 0;
};


#endif // DEVICES_LIST_HPP
