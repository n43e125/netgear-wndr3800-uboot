#include <common.h>
#include "ar7100_soc.h"

/******************************************************************************/
/*!
**  \brief ar7100_mem_config
**
**  This is a "C" level implementation of the memory configuration interface
**  for the AP94.  
**
**  \return RAM size in bytes
*/

int ar7100_mem_config(void)
{
	/* XXX - should be set based board configuration */
	*(volatile unsigned int *)0xb8050004 = 0x50C0;
	udelay(10);
	*(volatile unsigned int *)0xb8050018 = 0x1313;
	udelay(10);
	*(volatile unsigned int *)0xb805001c = 0x67;
	udelay(10);
	*(volatile unsigned int *)0xb8050010 = 0x1099;
	udelay(10);

    return (ar7100_ddr_find_size());
}

/******************************************************************************/
/*!
**  \brief ar7100_usb_initial_config
**
**  -- Enter Detailed Description --
**
**  \param param1 Describe Parameter 1
**  \param param2 Describe Parameter 2
**  \return Describe return value, or N/A for void
*/

phys_size_t initdram(int board_type)
{
    printf("b8050000: 0x%lx\n",* (unsigned long *)(0xb8050000));
    return (ar7100_mem_config());
}
