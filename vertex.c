/*
** EPITECH PROJECT, 2022
** B-PDG-300-PAR-3-1-PDGRUSH2-nicolas.humbert [WSL: Ubuntu]
** File description:
** vertex
*/

#include <stdio.h>
#include "vertex.h"
#include "new.h"

typedef struct
{
    Class   base;
    int     x, y, z;
}   VertexClass;

int number_of_intv(int x, int y, int z)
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

    if (z < 0) {
        compt++;
        z = z * (-1);
    }

    while (x > 10) {
        x /= 10;
        compt++;
    }
    while (y > 10) {
        y /= 10;
        compt++;
    }
    while (z > 10) {
        z /= 10;
        compt++;
    }
    return (compt + 1);
}

static void Vertex_ctor(VertexClass *this, va_list *args)
{
    if (!this || !args)
        raise("no class specified");
    this->x = va_arg(*args, int);
    this->y = va_arg(*args, int);
    this->z = va_arg(*args, int);
}

static void Vertex_dtor(VertexClass *this)
{
    this->x = 0;
    this->y = 0;
    this->z = 0;
}

static void *Vertex_to_string(VertexClass *this)
{
    size_t BUFSIZE = number_of_intv(this->x, this->y, this->z) + 19;
    char buf[BUFSIZE];

    snprintf(buf, BUFSIZE, "<Vertex (%d, %d, %d)>", this->x, this->y, this->z);
    return strdup(buf);
}

static void *add_vertex(VertexClass *this, VertexClass *add)
{
    VertexClass *res = NULL;
    int x, y, z;

    x = this->x + add->x;
    y = this->y + add->y;
    z = this->z + add->z;
    res = new(Vertex, x, y, z);
    return res;
}

static void *sub_vertex(VertexClass *this, VertexClass *sub)
{
    VertexClass *res = NULL;
    int x, y, z;

    x = this->x - sub->x;
    y = this->y - sub->y;
    z = this->z - sub->z;
    res = new(Vertex, x, y, z);
    return res;
}

static const VertexClass _description = {
    {   /* Class struct */
        .__size__ = sizeof(VertexClass),
        .__name__ = "vertex",
        .__ctor__ = (ctor_t)&Vertex_ctor,
        .__dtor__ = (dtor_t)&Vertex_dtor,
        .__str__ = (to_string_t)&Vertex_to_string,
        .__add__ = (binary_operator_t)&add_vertex,
        .__sub__ = (binary_operator_t)&sub_vertex,
        .__mul__ = NULL,
        .__div__ = NULL,
        .__eq__ = NULL,
        .__gt__ = NULL,
        .__lt__ = NULL
    },
    .x = 0,
    .y = 0,
    .z = 0
};

const Class   *Vertex = (const Class *)&_description;
