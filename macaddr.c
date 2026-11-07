
#include "arch.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined OS_LINUX || defined OS_HPUX || defined OS_AIX
#include <fcntl.h>
#include <unistd.h>
#endif

#ifdef OS_LINUX
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <linux/if.h>
#endif

#ifdef OS_HPUX
#include <netio.h>
#endif

#ifdef OS_AIX
#include <sys/ndd_var.h>
#include <sys/kinfo.h>
#endif

#ifdef OS_WINDOWS
#if 0 //version incomplete for w2000 and above
#include "stdafx.h"
#include <Windows.h>
#include <rpc.h>
#include <rpcdce.h>
#pragma comment(lib, "rpcrt4.lib")
#endif
#include <Windows.h>
#include <Iphlpapi.h>
#include <Assert.h>
#pragma comment(lib, "iphlpapi.lib")
#endif


static long mac_addr_sys ( u_char *addr)
{
/* implementation for Linux */
#ifdef OS_LINUX
    struct ifreq ifr;
    struct ifreq *IFR;
    struct ifconf ifc;
    char buf[1024];
    int s, i;
    int ok = 0;

    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s==-1) {
        return -1;
    }

    ifc.ifc_len = sizeof(buf);
    ifc.ifc_buf = buf;
    ioctl(s, SIOCGIFCONF, &ifc);

    IFR = ifc.ifc_req;
    for (i = ifc.ifc_len / sizeof(struct ifreq); --i >= 0; IFR++) {

        strcpy(ifr.ifr_name, IFR->ifr_name);
        if (ioctl(s, SIOCGIFFLAGS, &ifr) == 0) {
            if (! (ifr.ifr_flags & IFF_LOOPBACK)) {
                if (ioctl(s, SIOCGIFHWADDR, &ifr) == 0) {
                    ok = 1;
                    break;
                }
            }
        }
    }

    close(s);
    if (ok) {
        bcopy( ifr.ifr_hwaddr.sa_data, addr, 6);
    }
    else {
        return -1;
    }
    return 0;
#endif

/* implementation for HP-UX */
#ifdef OS_HPUX

#define LAN_DEV0 "/dev/lan0"

    intfd;
    struct fisiocnt_block;
    inti;
    charnet_buf[sizeof(LAN_DEV0)+1];
    char*p;

    (void)sprintf(net_buf, "%s", LAN_DEV0);
    p = net_buf + strlen(net_buf) - 1;

    /*
     * Get 802.3 address from card by opening the driver and interrogating it.
     */
    for (i = 0; i < 10; i++, (*p)++) {
        if ((fd = open (net_buf, O_RDONLY)) != -1) {
iocnt_block.reqtype = LOCAL_ADDRESS;
ioctl (fd, NETSTAT, &iocnt_block);
close (fd);

            if (iocnt_block.vtype == 6)
                break;
        }
    }

    if (fd == -1 || iocnt_block.vtype != 6) {
        return -1;
    }

bcopy( &iocnt_block.value.s[0], addr, 6);
return 0;

#endif /* HPUX */

/* implementation for AIX */
#ifdef OS_AIX

    int size;
    struct kinfo_ndd *nddp;

    size = getkerninfo(KINFO_NDD, 0, 0, 0);
    if (size <= 0) {
        return -1;
    }
    nddp = (struct kinfo_ndd *)malloc(size);

    if (!nddp) {
        return -1;
    }
    if (getkerninfo(KINFO_NDD, nddp, &size, 0) < 0) {
        free(nddp);
        return -1;
    }
    bcopy(nddp->ndd_addr, addr, 6);
    free(nddp);
    return 0;
#endif
#ifdef OS_WINDOWS

#if 0  //versione solo per windows 2000,xp e oltre
    int i;
    UUID uuid;
    UuidCreateSequential( &uuid );                              // Ask OS to create UUID
    for(i=2;i<8;i++)
      addr[i-2]=uuid.Data4[i];
    return 0;
#endif
        int i;
        IP_ADAPTER_INFO AdapterInfo[16];                        // Allocate information for up to 16 NICs
        DWORD dwBufLen = sizeof(AdapterInfo);           // Save the memory size of buffer
        //int dwBufLen = sizeof(AdapterInfo);           // Save the memory size of buffer

        DWORD dwStatus = GetAdaptersInfo(                       // Call GetAdapterInfo
        //int dwStatus = GetAdaptersInfo(                       // Call GetAdapterInfo
                AdapterInfo,                                                    // [out] buffer to receive data
                &dwBufLen);                                                             // [in] size of receive data buffer
        assert(dwStatus == ERROR_SUCCESS);
        PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;
        if(pAdapterInfo==NULL)return -1;
        for(i=0;i<6;i++)
        {
          addr[i]=(pAdapterInfo->Address)[i];
        }
        return 0;

#endif


/* Not implemented platforms */
return -1;
}

/***********************************************************************/
/*
 * Main (only for testing)
 */
#ifdef MAIN
int main( int argc, char **argv)
{
    long stat;
    int i;
    u_char addr[6];

    stat = mac_addr_sys( addr);
    if (0 == stat) {
        printf( "MAC address = ");
        for (i=0; i<6; ++i) {
            printf("%2.2x", addr[i]);
        }
        printf( "\n");
    }
    else {
        fprintf( stderr, "can't get MAC address\n");
        exit( 1);
    }
    return 0;
}
#endif

unsigned char* get_id()
{
  static unsigned char addr[6];
  if(mac_addr_sys(addr)==0)
    return addr;
  return NULL;
}

