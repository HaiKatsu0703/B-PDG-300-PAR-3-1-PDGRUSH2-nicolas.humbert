/*
** EPITECH PROJECT, 2022
** B-PDG-300-PAR-3-1-PDGRUSH2-nicolas.humbert [WSL: Ubuntu]
** File description:
** char
*/

#include <stdio.h>
#include "char.h"
#include "new.h"

typedef struct
{
    Class   base;
    char c;
}   CharClass;

static void Char_ctor(CharClass *this, va_list *args)
{
    if (!this || !args)
        raise("no class specified");
    this->c = (char)va_arg(*args, int);
}

static void Char_dtor(CharClass *this)
{
    (void)this;
}

static void *Char_to_string(CharClass *this)
{
    size_t BUFSIZE = 12;
    char buf[BUFSIZE];

    snprintf(buf, BUFSIZE, "<Char (%c)>", this->c);
    return strdup(buf);
}

static void *add_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    res = new(Char, this->c + add->c);
    return res;
}

static void *sub_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    res = new(Char, this->c - add->c);
    return res;
}

static void *mul_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    res = new(Char, this->c * add->c);
    return res;
}

static void *div_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    res = new(Char, this->c / add->c);
    return res;
}

static bool eq_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    return (this->c == add->c);
}

static bool gt_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    return (this->c > add->c);
}

static bool lt_char(CharClass *this, CharClass *add)
{
    CharClass *res = NULL;

    if (!this || !add)
        raise("no class specified");
    return (this->c < add->c);
}

static const CharClass _description = {
    {   /* Class struct */
        .__size__ = sizeof(CharClass),
        .__name__ = "Char",
        .__ctor__ = (ctor_t)&Char_ctor,
        .__dtor__ = (dtor_t)&Char_dtor,
        .__str__ = (to_string_t)&Char_to_string,
        .__add__ = (binary_operator_t)&add_char,
        .__sub__ = (binary_operator_t)&sub_char,
        .__mul__ = (binary_operator_t)&mul_char,
        .__div__ = (binary_operator_t)&div_char,
        .__eq__ = (binary_comparator_t)&eq_char,
        .__gt__ = (binary_comparator_t)&gt_char,
        .__lt__ = (binary_comparator_t)&lt_char,
    },
    .c = 0
};

const Class *Char = (const Class *)&_description;