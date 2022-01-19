/*
** EPITECH PROJECT, 2021
** Paradigms Seminar
** File description:
** Exercice 02
*/

#include <stdio.h>
#include "point.h"
#include "new.h"

typedef struct
{
    Class   base;
    int     x, y;
}   PointClass;

int number_of_intp(int x, int y)
{
    int compt = 0;

    if (x < 0) {
        compt++;
        x = x * (-1);
    }
    if (y < 0) {
        compt++;
        y = y * (-1);
    }
    while (x > 10) {
        x /= 10;
        compt++;
    }
    while (y > 10) {
        y /= 10;
        compt++;
    }
    return (compt + 1);
}

static void Point_ctor(PointClass *this, va_list *args)
{
    if (!this || !args)
        raise("no class specified");
    this->x = va_arg(*args, int);
    this->y = va_arg(*args, int);
}

static void Point_dtor(PointClass *this)
{
    this->x = 0;
    this->y = 0;
}

static void *Point_to_string(PointClass *this)
{
    size_t BUFSIZE = number_of_intp(this->x, this->y) + 15;
    char buf[BUFSIZE];

    snprintf(buf, BUFSIZE, "<Point (%d, %d)>", this->x, this->y);
    return strdup(buf);
}

static void *add_point(PointClass *this, PointClass *add)
{
    PointClass *res = NULL;
    int x, y;

    x = this->x + add->x;
    y = this->y + add->y;
    res = new(Point, x, y);
    return res;
}

static void *sub_point(PointClass *this, PointClass *add)
{
    PointClass *res = NULL;
    int x, y;

    x = this->x - add->x;
    y = this->y - add->y;
    res = new(Point, x, y);
    return res;
}

static const PointClass _description = {
    {   /* Class struct */
        .__size__ = sizeof(PointClass),
        .__name__ = "Point",
        .__ctor__ = (ctor_t)&Point_ctor,
        .__dtor__ = (dtor_t)&Point_dtor,
        .__str__ = (to_string_t)&Point_to_string,
        .__add__ = (binary_operator_t)&add_point,
        .__sub__ = (binary_operator_t)&sub_point,
        .__mul__ = NULL,
        .__div__ = NULL,
        .__eq__ = NULL,
        .__gt__ = NULL,
        .__lt__ = NULL
    },
    .x = 0,
    .y = 0
};

const Class   *Point = (const Class *)&_description;
