/*
** EPITECH PROJECT, 2022
** B-PDG-300-PAR-3-1-PDGRUSH2-nicolas.humbert [WSL: Ubuntu-20.04]
** File description:
** new
*/

#include <malloc.h>
#include <assert.h>
#include "new.h"

// Object  *new(const Class *class, ...)
// {
//     va_list ap;

//     class = malloc(sizeof(class));
//     class->__ctor__(class, ap);
//     va_end(ap);
//     return class;
// }

Object *new (const Class *class, ...)
{ 
    Class *p;
    va_list ap;

    va_start(ap, class);
    p = va_new(class, &ap);
    va_end(ap);
    return (Object *)p;
}

Object  *va_new(const Class *class, va_list *ap)
{
    Class *p;

    if (!class)
        raise("no class given");
    if (!class->__size__)
        raise("no class size given");
    p = malloc(class->__size__);
    if (!p)
        raise("No memory allocated");
    p = memcpy(p, class, class->__size__);
    if (!p)
        raise("No memory allocated");
    p->__ctor__(p, ap);
   return (Object *)p;
}

void    delete(Object *ptr)
{
    Class *p = (Class *)ptr;

    p->__dtor__(ptr);
    free(ptr);
}