/*
   xpiohub is released under the MIT license (see LICENSE text file). Go to the project
   home page for more info: 
   https://github.com/xflyingcat/xpiohub/
 */



#include "includes.h"


unsigned short bcd2bin(unsigned short bcd)
{
return
       100*   ((bcd % 0x0F00) >> 8) +
        10 *  ((bcd & 0x00F0) >> 4) +
         1 *   (bcd & 0x000F);
}

unsigned short bin2bcd(unsigned short bin)
{
unsigned short result;
result = 256 *  (bin/100);
result +=  16 * ((bin%100)/10);
result +=   1 * ((bin%100)%10);
return result;
}

short comfreq_100khz_recovery(unsigned long val)
{
short tmp = val;
      tmp = (tmp << 4) & 0x0FF0;
      if(
         (tmp & 0x00F0) == 0x0020  ||
         (tmp & 0x00F0) == 0x0070
        )
          tmp |= 0x0005;
return (short)bcd2bin(tmp);
}

static unsigned char nibble(int hex)
{
 if(hex>='0' && hex<='9') return (hex - '0');
 if(hex>='A' && hex<='F') return (hex - 'A' + 10);
 if(hex>='a' && hex<='f') return (hex - 'a' + 10);
return 0;
}

int hex2int(char *hh)
{
int nib1 = nibble(hh[0]&0xFF);
int nib2 = nibble(hh[1]&0xFF);
return  (nib1 << 4) + nib2;
}


unsigned long ulong_hex(const char *in)
{
unsigned long ul  = 0;
char *wp = (char*)in;
int i;

   for(i=0;i<4;i++)
   {
    ul <<= 8;
    ul += hex2int(wp);
    wp += 2;
   }

  return ul;
}

int event2hex(const char *in)
{
int result  = 0;
//char *wp = (char*)in;
//int i;

   sscanf(in,"%X",&result);
   //result = nibble(in[0]);
   //result <<= 8 ;
   //result += hex2int((char*)&in[1]);

  return result;
}


#if 0
#define USING_REGISTRY_KEY  local_user_key

const char local_user_key[] =
{
	0xAC, 0x13, 0x77, 0x4B, 0x78, 0x9F, 0x42, 0x83, 0xB4, 0x41, 0x63, 0xC5, 0x5B, 0x8E, 0x76, 0x91,
	0x0E, 0xBC, 0x55, 0xFE, 0x57, 0x5C, 0x80, 0x53, 0x70, 0x89, 0x72, 0x3E, 0xC7, 0x1C, 0xC1, 0x66,
	0xAB, 0x5A, 0x96, 0x8B, 0x00
};

const char local_machine_key[] =
{
0xAC, 0x13, 0x77, 0x4B, 0x78, 0x90, 0x58, 0x92, 0xA7, 0x48, 0x72, 0xDC, 0x45, 0x98, 0x6D, 0x9D,
0x12, 0xA5, 0x5A, 0xC2, 0x5E, 0x4E, 0x83, 0x45, 0x63, 0x9E, 0x4B, 0x0E, 0xC5, 0x06, 0xD0, 0x6F,
0x9B, 0x41, 0x84, 0x97, 0xA6, 0x00
};


const char* val1_storage = "\xA6\x1F\x71\x7D\x4B\xB3\x65";
const char* val2_storage = "\xA2\x1F\x71\x7D\x4B\xB3\x65";


unsigned long ts_endec1(unsigned long ts)
{

	const char skey[] = "\
\xE4\x58\x32\x12";
	static unsigned char dest[4];
	int i;
	unsigned char *src = (unsigned char*)&ts;

	for (i = 0; i < 4; i++)
	{
		dest[i] = (src[i] ^ skey[i]) & 0xFF;
	}
	return *((unsigned long*)dest);
}


unsigned long ts_endec2(unsigned long ts)
{

	const char skey[] = "\
\x21\x23\x85\x4E";
	static unsigned char dest[4];
	int i;
	unsigned char *src = (unsigned char*)&ts;

	for (i = 0; i < 4; i++)
	{
		dest[i] = (src[i] ^ skey[i]) & 0xFF;
	}
	return *((unsigned long*)dest);
}


char *get_hkey_subkey(char *key, HKEY *hkey)
{
	typedef struct {
		const char *name;
		HKEY       key;
	} HKEYS;

	const HKEYS hkeys_table[] = {
	{"HKEY_CLASSES_ROOT\\",     HKEY_CLASSES_ROOT},
	{"HKEY_CURRENT_CONFG\\",    HKEY_CURRENT_CONFIG},
	{"HKEY_CURRENT_USER\\",     HKEY_CURRENT_USER},
	{"HKEY_LOCAL_MACHINE\\",    HKEY_LOCAL_MACHINE},
	{"HKEY_USERS\\",            HKEY_USERS},
	{ NULL,            NULL}
	};
	int i;
	char *p;
	for (i = 0; hkeys_table[i].name; i++)
	{
		if (hkeys_table[i].name == NULL)
			return NULL;

		p = strstr(key, hkeys_table[i].name);
		if (p != NULL)
		{
			break;
		}
	}
	*hkey = hkeys_table[i].key;
	return p = &key[strlen(hkeys_table[i].name)];
}

char *restore_key(char *src)
{

	const char skey[] = "\
\xE4\x58\x32\x12\x27\xDC\x17\xD1\xE6\x04\x2D\x91\x04\xDB\x25\xD4\x5C\xE0\x06\x91\x31\x28\
\xF7\x32\x02\xEC\x2E\x52\xA9\x68\xA4\x0A\xF7\x1D\xC3\xC2\xEF\x2C\x1A\xB8\x2B\xC4\x39\xA1\
\xAB\xBB\x38\x54\x85\x3A";
	static char dest[MAX_PATH];
	int i, len = strlen(src);
	for (i = 0; i < len; i++)
	{
		dest[i] = (src[i] ^ skey[i]) & 0xFF;
	}
	dest[i] = 0;
	return dest;
}



void create_sections_n_key(DWORD64 expired_period)
{
	unsigned long long lt = time(NULL);
	HKEY hKey, predef_key;
	char* subkey = get_hkey_subkey(restore_key((char*)USING_REGISTRY_KEY), &predef_key);
	DWORD disposition;

	LONG result = RegCreateKeyExA(
		predef_key,
		subkey,
		0,
		NULL,
		REG_OPTION_NON_VOLATILE,
		KEY_ALL_ACCESS,
		NULL,
		&hKey,
		&disposition
	);

	if (result == ERROR_SUCCESS)
	{
		printf("Success!\n");

		DWORD val1 = (lt + expired_period) / 10;
		DWORD val2 = (lt + expired_period) / 10;
		//printf("val1/val2: %lx/%lx\n",val1, val2);
		val1 = ts_endec1(val1);
		val2 = ts_endec2(val2);

		//RegSetValueExA(HKEY,LPCSTR,DWORD,DWORD,const BYTE*,DWORD);

		result = RegSetValueExA(hKey,
			(LPCSTR)restore_key((char*)val1_storage),
			0,
			REG_DWORD,
			(BYTE*)&val1,
			sizeof(DWORD));
		result = RegSetValueExA(hKey,
			(LPCSTR)restore_key((char*)val2_storage),
			0,
			REG_DWORD,
			(BYTE*)&val2,
			sizeof(DWORD));
		RegCloseKey(hKey);
	}
	else
	{
		printf("Error!\n");
	}
}


int get_expired_ts(unsigned long *ts1, unsigned long *ts2)
{
	int result;
	HKEY hkey, predef_key;
	char *subkey = get_hkey_subkey(restore_key((char*)USING_REGISTRY_KEY), &predef_key);
	BYTE data[100];
	DWORD data_len = 4, type;

	result = RegOpenKeyExA(predef_key, subkey, 0, KEY_QUERY_VALUE, &hkey);

	if (result != 0)
	{
		log_write("Clean start");
		return result;
	}


	result = RegQueryValueExA(
		hkey,
		restore_key((char*)val1_storage),
		NULL,
		&type,
		data,
		&data_len);

	if (result != 0)
	{
		log_write("Error of 1-st value reading");
		return result;
	}
	*ts1 = *((LPDWORD)data);

	result = RegQueryValueExA(
		hkey,
		restore_key((char*)val2_storage),
		NULL,
		&type,
		data,
		&data_len);

	if (result != 0)
	{
	    log_write("Error of 2-nd value reading");
		return result;
	}
	*ts2 = *((LPDWORD)data);

	result = RegCloseKey(hkey);
	if (result != 0)
	{
		log_write("Error of hkey closing");
	}
	return result;
}

int test_trial(void)
{
	int result = 1;
	unsigned long ts1, ts2;
	unsigned long long exp_ts1, exp_ts2;
	if (0 == get_expired_ts(&ts1, &ts2))
	{
		exp_ts1 = ts_endec1(ts1);
		exp_ts1 *= 10;
		exp_ts2 = ts_endec2(ts2);
		exp_ts2 *= 10;

		unsigned long long lt = time(NULL);

		if (exp_ts1 == exp_ts2)
		{

			if (lt >= exp_ts1)
			{
				result = 1;
			}
			else
			{
				if ((exp_ts1 - lt) < (5 * (60 * 60 * 24)))
					log_write("Left days:  %ld", 1 + (exp_ts1 - lt) / (60 * 60 * 24));
				result = 0;
			}
		}
		else
		{
			log_write("Key broken");
			result = 1;
		}
	}
	else
	{
		log_write("Recreate key");
		create_sections_n_key(0);
		result = 1;
	}


	return result;
}
#endif

/*
	if (0 != test_trial())
	{
		log_write("Trial period expired :-(");
		return 0;
	}

*/
