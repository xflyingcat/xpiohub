/*
   xpiohub is released under the MIT license (see LICENSE text file). Go to the project
   home page for more info:
   https://github.com/xflyingcat/xpiohub/
 */


#ifndef __SIMSIDE_H__
#define __SIMSIDE_H__
float main_callback(float elapsedPrev, float elapsedFlight, int counter, void *ptr);
void pass_to_sim(ULONG64 ev_container,int level);
void reload_datarefs(void);
void re_register_all(void);
#endif
