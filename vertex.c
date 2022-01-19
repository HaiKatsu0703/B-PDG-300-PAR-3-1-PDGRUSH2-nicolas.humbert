/*
** EPITECH PROJECT, 2022
** B-PDG-300-PAR-3-1-PDGRUSH2-nicolas.humbert [WSL: Ubuntu]
** File description:
** vertex
*/

#include <stdio.h>
#include "vertex.h"

typedef struct
{
    Class   base;
    int     x, y, z;
}   VertexClass;

int number_of_intv(int x, int y, int z)
{
    int compt = 0;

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

static const VertexClass _description = {
    {   /* Class struct */
        .__size__ = sizeof(VertexClass),
        .__name__ = "vertex",
        .__ctor__ = (ctor_t)&Vertex_ctor,
        .__dtor__ = (dtor_t)&Vertex_dtor,
        .__str__ = (to_string_t)&Vertex_to_string,
        .__add__ = NULL,    /* Implement this method for exercice 03 */
        .__sub__ = NULL,    /* Implement this method for exercice 03 */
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
