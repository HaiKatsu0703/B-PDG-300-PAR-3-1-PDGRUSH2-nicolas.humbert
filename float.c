/*
** EPITECH PROJECT, 2022
** B-PDG-300-PAR-3-1-PDGRUSH2-nicolas.humbert [WSL: Ubuntu-20.04]
** File description:
** float
*/

#include <stddef.h>
#include <stdarg.h>
#include <stdbool.h>
#include "float.h"
#include "new.h"

typedef struct
{
    Class   base;
    float     x;
}   FloatClass;

static void Float_ctor(FloatClass *this, va_list *args)
{
    if (this == NULL)
        raise ("Bad class passed");
    if (args == NULL)
        raise ("Bad arguments passed");
    this->x = (float)va_arg(*args, double);
}

static void Float_dtor(FloatClass *this)
{
    (void*)this;
}

static void *Float_str(FloatClass *this)
{
    char buff[69];

    snprintf(buff, 69, "%f", this->x);
    return strdup(buff);
}

static void *Float_add(FloatClass *this, FloatClass *add)
{
    FloatClass *res = NULL;

    res = new(Float, this->x + add->x);
    return res;
}

static void *Float_sub(FloatClass *this, FloatClass *add)
{
    FloatClass *res = NULL;

    res = new(Float, this->x - add->x);
    return res;
}

static void *Float_div(FloatClass *this, FloatClass *add)
{
    FloatClass *res = NULL;

    res = new(Float, this->x * add->x);
    return res;
}

static void *Float_mul(FloatClass *this, FloatClass *add)
{
    FloatClass *res = NULL;

    res = new(Float, this->x / add->x);
    return res;
}

static bool Float_eq(FloatClass *this, FloatClass *other)
{
    if (this->x == other->x)
        return true;
    return false;
}

static bool Float_gt(FloatClass *this, FloatClass *other)
{
    if (this->x > other->x)
        return true;
    return false;
}

static bool Float_lt(FloatClass *this, FloatClass *other)
{
    if (this->x < other->x)
        return true;
    return false;
}

static const FloatClass _description = {
    {
        .__size__ = sizeof(FloatClass),
        .__name__ = "Float",
        .__ctor__ = (ctor_t)&Float_ctor,
        .__dtor__ = (dtor_t)&Float_dtor, 
        .__str__ = (to_string_t)&Float_str, 
        .__add__ = (binary_operator_t)&Float_add, 
        .__sub__ = (binary_operator_t)&Float_sub,
        .__mul__ = (binary_operator_t)&Float_mul,
        .__div__ = (binary_operator_t)&Float_div,
        .__eq__ = (binary_comparator_t)&Float_eq,
        .__gt__ = (binary_comparator_t)&Float_gt,
        .__lt__ = (binary_comparator_t)&Float_lt,
    },
    .x = 0.f,
};

const Class *Float = (const Class *)&_description;