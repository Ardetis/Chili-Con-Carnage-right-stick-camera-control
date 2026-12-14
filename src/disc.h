// PARAM.SFO reader for the two identity fields. No unaligned word loads.
static unsigned field(const u8 *p) {
    return p[0] | p[1]<<8 | p[2]<<16 | (unsigned)p[3]<<24;
}
static int equal_at(const u8 *buf,unsigned n,unsigned offset,const char *s) {
    unsigned length=strlen(s)+1;
    return offset<n && length<=n-offset && !memcmp(buf+offset,s,length);
}
static int disc_matches(const u8 *buf,unsigned n) {
    if (n<20 || field(buf)!=0x46535000) return 0;
    unsigned keys=field(buf+8), data=field(buf+12), count=field(buf+16);
    if (keys<20 || keys>=data || data>=n || count>(keys-20)/16) return 0;
    int mask=0;
    for (unsigned i=0;i<count;++i) {
        const u8 *entry=buf+20+16*i;
        unsigned label=keys+(field(entry)&65535), off=field(entry+12);
        if (off>=n-data) return 0;
        if (equal_at(buf,data,label,"DISC_ID")) {
            if (equal_at(buf,n,data+off,"ULUS10216")) mask|=1;
            else if (equal_at(buf,n,data+off,"ULES00629")) mask|=4;
            else return 0;
        }
        if (equal_at(buf,data,label,"DISC_VERSION")) {
            if (equal_at(buf,n,data+off,"1.02")) mask|=2;
            else if (equal_at(buf,n,data+off,"1.00")) mask|=8;
            else return 0;
        }
    }
    return mask==3 ? 1 : mask==12 ? 2 : 0;
}
static int check_disc(void) {
    static u8 sfo[1024];
    int fd=sceIoOpen("disc0:/PSP_GAME/PARAM.SFO",PSP_O_RDONLY,0);
    if (fd<0) return -1;
    int n=sceIoRead(fd,sfo,sizeof sfo);
    sceIoClose(fd);
    if (n<=0) return -1;
    return disc_matches(sfo,n);
}
