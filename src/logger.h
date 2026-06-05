/*
   xpiohub is released under the MIT license (see LICENSE text file). Go to the project
   home page for more info: 
   https://github.com/xflyingcat/xpiohub/
 */


#ifndef __LOGGER_H__
#define __LOGGER_H__

int log_write(const char* str, ... );
void log_remove(void);
int log_printf(const char* str, ... );
#endif

