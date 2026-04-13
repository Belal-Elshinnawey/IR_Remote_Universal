// Copyright 2019 - David Conran (@crankyoldgit)

#ifndef I18N_H_
#define I18N_H_

#include "ir_Class.h"

#ifndef _IR_LOCALE_
#define _IR_LOCALE_ en-AU
#endif

#define ENQUOTE_(x) #x
#define ENQUOTE(x) ENQUOTE_(x)

#ifdef _IR_LOCALE_
#include ENQUOTE(locale/_IR_LOCALE_.h)
#endif

#include "locale/defaults.h"

#endif
