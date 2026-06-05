/*
   xpiohub is released under the MIT license (see LICENSE text file). Go to the project
   home page for more info: 
   https://github.com/xflyingcat/xpiohub/
 */



#include "stdio.h"
#include "stdlib.h"
#include <windows.h>
#include "pipes.h"


DWORD WINAPI pipe_thread(LPVOID parms)
{
	printf("Pipe Server started\n");
	char buffer[FIFO_LENGTH];
	DWORD cnt, i;
	pipe_server_class *p = (pipe_server_class*)parms;
	p->pipe = CreateNamedPipeA(p->name,
		PIPE_ACCESS_DUPLEX,
		PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
		2,
		FIFO_LENGTH,
		FIFO_LENGTH,
		50,
		NULL);


	while (p->pipe != INVALID_HANDLE_VALUE)
	{
		printf("Waiting for connect\n");
		if (ConnectNamedPipe(p->pipe, NULL) != FALSE)   // wait for someone to connect to the pipe
		{
			printf("Client connected\n");
			while (ReadFile(p->pipe, buffer, sizeof(buffer) - 1, &cnt, NULL) != FALSE)
			{
				p->critical_enter();
				for (i = 0; i < cnt; i++)
				{
					p->push(buffer[i]);
				}
				p->critical_exit();
			}
		}
		printf("Disconnect\n");
		DisconnectNamedPipe(p->pipe);
	}

	return 0;
}


