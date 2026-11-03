#pragma once

#include "Order.h"

class OrderModify
{
private:
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity quantity_;

public:
    OrderModify(OrderId orderid, Side side, Price price, Quantity quantity)
        : orderId_(orderid)
        , side_(side)
        , price_(price)
        , quantity_(quantity) 
    { }

    OrderId GetOrderId() const { return orderId_; }
    Price GetPrice() const { return price_; }
    Side GetSide() const { return side_; }
    Quantity GetQuantity() const { return quantity_; }

    OrderPointer ToOrderPointer(OrderType orderType) const 
    {
        return std::make_shared<Order>(orderType, GetOrderId(), GetSide(), GetPrice(), GetQuantity());
    }
};