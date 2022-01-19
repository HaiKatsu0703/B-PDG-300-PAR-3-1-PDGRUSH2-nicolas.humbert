/*
** EPITECH PROJECT, 2022
** B-PDG-300-PAR-3-1-PDGRUSH2-nicolas.humbert
** File description:
** int
*/

#include <stdio.h>
#include <stdbool.h>

#include "int.h"
#include "point.h"
#include "new.h"

typedef struct
{
    Class   base;
    int     x;
}   IntClass;

int number_of_intv_2(int x)
{
    int compt = 0;

    if (x < 0) {
        compt++;
        x = x * (-1);
    }

    while (x > 10) {
        x /= 10;
        compt++;
    }
    return (compt + 1);
}
static void Int_ctor(IntClass *this, va_list *args)
{
    if (!this || !args)
        raise("no class specified");
    this->x = va_arg(*args, int);
}

static void Int_dtor(IntClass *this)
{
    this->x = 0;
}

static void *Int_to_string(IntClass *this)
{
    size_t BUFSIZE = number_of_intv_2(this->x) + 19;
    char buf[BUFSIZE];

    snprintf(buf, BUFSIZE, "<Int (%d)>", this->x);
    return strdup(buf);
}

static void *add_Int(IntClass *this, IntClass *add)
{
    IntClass *res = NULL;
    int x;

    x = this->x + add->x;
    res = new(Int, x);
    return res;
}

static void *sub_Int(IntClass *this, IntClass *sub)
{
    IntClass *res = NULL;
    int x;

    x = this->x - sub->x;
    res = new(Int, x);
    return res;
}

static void *mul_Int(IntClass *this, IntClass *sub)
{
    IntClass *res = NULL;
    int x;

    x = this->x * sub->x;
    res = new(Int, x);
    return res;
}

static void *div_Int(IntClass *this, IntClass *sub)
{
    IntClass *res = NULL;
    int x;

    if (sub->x == 0)
        raise("mathematical error");
    x = this->x / sub->x;
    res = new(Int, x);
    return res;
}

static bool gt_Int(IntClass *this, IntClass *sub)
{
    IntClass *res = NULL;

    if (this->x > sub->x)
        return true;
    return false;
}

static bool lt_Int(IntClass *this, IntClass *sub)
{
    IntClass *res = NULL;

    if (this->x < sub->x)
        return true;
    return false;
}

static bool eq_Int(IntClass *this, IntClass *sub)
{
    IntClass *res = NULL;

    if (this->x == sub->x)
        return true;
    return false;
}

static const IntClass _description = {
    {   /* Class struct */
        .__size__ = sizeof(IntClass),
        .__name__ = "Int",
        .__ctor__ = (ctor_t)&Int_ctor,
        .__dtor__ = (dtor_t)&Int_dtor,
        .__str__ = (to_string_t)&Int_to_string,
        .__add__ = (binary_operator_t)&add_Int,
        .__sub__ = (binary_operator_t)&sub_Int,
        .__mul__ = (binary_operator_t)&mul_Int,
        .__div__ = (binary_operator_t)&div_Int,
        .__eq__ = (binary_comparator_t)&eq_Int,
        .__gt__ = (binary_comparator_t)&gt_Int,
        .__lt__ = (binary_comparator_t)&lt_Int
    },
    .x = 0
};

const Class   *Int = (const Class *)&_description;