/*
   xpiohub is released under the MIT license (see LICENSE text file). Go to the project
   home page for more info: 
   https://github.com/xflyingcat/xpiohub/
 */


#include "includes.h"

int log_write(const char* str, ... );
void set_log_file_path(char *path);


void log_remove(void)
{
  char cmd[MAX_PATH];
  sprintf(cmd, "del /F /Q Resources\\plugins\\%s", MCP_LOG);
  system(cmd);
}


int log_write(const char* str, ... )
{

struct tm *tm_tmp;
time_t lt;
va_list arp;
FILE* fp;
char datetime[40];
char tmp_path[MAX_PATH];
  lt = time(NULL);
  tm_tmp = localtime(&lt);
  strftime(datetime, 31,"%d.%m.%Y-%H:%M:%S ",tm_tmp);

  sprintf(tmp_path, "Resources\\plugins\\%s",MCP_LOG);

if(0==strcmp(config.mode_log,"on") || 0==strcmp(config.mode_log,"ON"))
{

  if((fp = fopen(tmp_path,"a")))
  {
   fprintf(fp,datetime);
   va_start(arp, str);
     vfprintf(fp,str,arp);
   va_end(arp);
   fprintf(fp,"\n");
   fclose(fp);
  }
}
return 0;
}


int log_printf(const char* str, ... )
{

va_list arp;
FILE* fp;
char tmp_path[MAX_PATH];
if(0==strcmp(config.mode_log,"on") || 0==strcmp(config.mode_log,"ON"))
{
  sprintf(tmp_path, "Resources\\plugins\\%s", MCP_LOG);
  if((fp = fopen(tmp_path,"a")))
  {
   va_start(arp, str);
     vfprintf(fp,str,arp);
   va_end(arp);
   fclose(fp);
  }
}
  va_start(arp, str);
     vprintf(str,arp);
   va_end(arp);


return 0;
}


