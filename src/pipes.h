/*
   xpiohub is released under the MIT license (see LICENSE text file). Go to the project
   home page for more info: 
   https://github.com/xflyingcat/xpiohub/
 */


#ifndef __PIPES_H__
#define __PIPES_H__
#include <windows.h>

#define UTILITY_PIPE_SERVER    "\\\\.\\pipe\\xpffbld_util"
#define PLUGIN_PIPE_SERVER     "\\\\.\\pipe\\xpffbld_plugin"

#define FIFO_LENGTH   1000

DWORD WINAPI pipe_thread(LPVOID parms);

class pipe_server_class
{
private:
	unsigned char fifo_buff[FIFO_LENGTH];
	int  push_indx;
	int  pop_indx;
	int  fifo_size;
	HANDLE mutex;

	unsigned char  *hex_line(unsigned char *adr, int len)
	{
		unsigned char *wp = adr;
		int i;
		for (i = 0; i < len; i++)
			printf(" %02X", *wp++);

		for (i = len; i < 16; i++)
			printf("   ");


		printf("  ");

		wp = adr;
		for (i = 0; i < len; i++)
		{
			if ((((char)*wp) > 31) && (((unsigned char)*wp) < 128))
			{
				printf("%c", *wp++);
			}
			else
			{
				wp++;
				printf(".");
			}
		}
		return (unsigned char*)(adr + len);
	}


public:
	HANDLE pipe, thread;
	char name[MAX_PATH];

	pipe_server_class()
	{

	}

	void start(const char *pname)
	{
		pipe = INVALID_HANDLE_VALUE;
		strncpy(name, pname,MAX_PATH-1);
		push_indx = 0;
		pop_indx = 0;
		fifo_size = sizeof(fifo_buff);
		mutex = CreateMutex(
			NULL,              // default security attributes
			FALSE,             // initially not owned
			NULL);             // unnamed mutex

		thread = CreateThread(NULL, 0, pipe_thread, this, 0, NULL);
	}

	void stop(void)
	{
		TerminateThread(thread, 0);
		DisconnectNamedPipe(pipe);
		CloseHandle(pipe);
	}

	int push(unsigned char data)
	{
		int indx;
		indx = push_indx + 1;
		indx = indx % fifo_size;
		if (indx == pop_indx)
			return 0; // fifo is full
		fifo_buff[indx] = data;
		push_indx = indx;
		return 1;
	}

	int pop(unsigned char *data)
	{
		int indx;
		if (push_indx == pop_indx)
			return 0; // fifo is empty
		indx = pop_indx + 1;
		indx = indx % fifo_size;
		*data = fifo_buff[indx];
		pop_indx = indx;
		return 1;
	}

	void critical_enter(void)
	{
		WaitForSingleObject(mutex, INFINITE);
	}

	void critical_exit(void)
	{
		ReleaseMutex(mutex);
	}




	void hexdump(void *adr, int len)
	{
		unsigned char *st_adr = (unsigned char *)adr;
		int i;
		unsigned int cur_adr;
		unsigned char *cur_ptr;

		cur_ptr = st_adr;
		cur_adr = 0;

		for (i = 0; i < (len >> 4); i++)
		{
			printf("\n%04X: ", cur_adr);
			cur_ptr = hex_line(cur_ptr, 16);
			cur_adr += 16;
		}
		if ((len & 0xf) != 0)
		{
			printf("\n%04X: ", cur_adr);
			hex_line(cur_ptr, len & 0xf);
		}
		printf("\n");
	}

	int read_pipe(unsigned char *buf, int cnt)
	{
		int i;
		unsigned char bt;
		critical_enter();
		for (i = 0; i < cnt; i++)
		{
			if (pop(&bt))
				buf[i] = bt;
			else
				break;
		}
		critical_exit();
		return i;
	}


};




#endif

