#include "tls_foundation.h"

static const fadal_net_u32 k[64] = {
    0x428a2f98U,0x71374491U,0xb5c0fbcfU,0xe9b5dba5U,0x3956c25bU,0x59f111f1U,0x923f82a4U,0xab1c5ed5U,
    0xd807aa98U,0x12835b01U,0x243185beU,0x550c7dc3U,0x72be5d74U,0x80deb1feU,0x9bdc06a7U,0xc19bf174U,
    0xe49b69c1U,0xefbe4786U,0x0fc19dc6U,0x240ca1ccU,0x2de92c6fU,0x4a7484aaU,0x5cb0a9dcU,0x76f988daU,
    0x983e5152U,0xa831c66dU,0xb00327c8U,0xbf597fc7U,0xc6e00bf3U,0xd5a79147U,0x06ca6351U,0x14292967U,
    0x27b70a85U,0x2e1b2138U,0x4d2c6dfcU,0x53380d13U,0x650a7354U,0x766a0abbU,0x81c2c92eU,0x92722c85U,
    0xa2bfe8a1U,0xa81a664bU,0xc24b8b70U,0xc76c51a3U,0xd192e819U,0xd6990624U,0xf40e3585U,0x106aa070U,
    0x19a4c116U,0x1e376c08U,0x2748774cU,0x34b0bcb5U,0x391c0cb3U,0x4ed8aa4aU,0x5b9cca4fU,0x682e6ff3U,
    0x748f82eeU,0x78a5636fU,0x84c87814U,0x8cc70208U,0x90befffaU,0xa4506cebU,0xbef9a3f7U,0xc67178f2U
};

static fadal_net_u32 rotr(fadal_net_u32 x, fadal_net_u32 n) { return (x >> n) | (x << (32U - n)); }
static fadal_net_u32 be32(const fadal_net_u8 *p) { return ((fadal_net_u32)p[0] << 24) | ((fadal_net_u32)p[1] << 16) | ((fadal_net_u32)p[2] << 8) | p[3]; }
static void putbe32(fadal_net_u8 *p, fadal_net_u32 x) { p[0]=(fadal_net_u8)(x>>24); p[1]=(fadal_net_u8)(x>>16); p[2]=(fadal_net_u8)(x>>8); p[3]=(fadal_net_u8)x; }

static void transform(fadal_sha256_context *c, const fadal_net_u8 block[64]) {
    fadal_net_u32 w[64], a,b,d,e,f,g,h,cc,t1,t2;
    fadal_net_u32 i;
    for (i=0;i<16;i++) w[i]=be32(block+i*4);
    for (i=16;i<64;i++) { fadal_net_u32 s0=rotr(w[i-15],7)^rotr(w[i-15],18)^(w[i-15]>>3); fadal_net_u32 s1=rotr(w[i-2],17)^rotr(w[i-2],19)^(w[i-2]>>10); w[i]=w[i-16]+s0+w[i-7]+s1; }
    a=c->state[0]; b=c->state[1]; cc=c->state[2]; d=c->state[3]; e=c->state[4]; f=c->state[5]; g=c->state[6]; h=c->state[7];
    for (i=0;i<64;i++) { fadal_net_u32 s1=rotr(e,6)^rotr(e,11)^rotr(e,25); fadal_net_u32 ch=(e&f)^((~e)&g); t1=h+s1+ch+k[i]+w[i]; fadal_net_u32 s0=rotr(a,2)^rotr(a,13)^rotr(a,22); fadal_net_u32 maj=(a&b)^(a&cc)^(b&cc); t2=s0+maj; h=g; g=f; f=e; e=d+t1; d=cc; cc=b; b=a; a=t1+t2; }
    c->state[0]+=a; c->state[1]+=b; c->state[2]+=cc; c->state[3]+=d; c->state[4]+=e; c->state[5]+=f; c->state[6]+=g; c->state[7]+=h;
}

void fadal_sha256_init(fadal_sha256_context *c) {
    c->state[0]=0x6a09e667U; c->state[1]=0xbb67ae85U; c->state[2]=0x3c6ef372U; c->state[3]=0xa54ff53aU;
    c->state[4]=0x510e527fU; c->state[5]=0x9b05688cU; c->state[6]=0x1f83d9abU; c->state[7]=0x5be0cd19U;
    c->block_length=0; c->total_low=0; c->total_high=0;
}

void fadal_sha256_update(fadal_sha256_context *c, const fadal_net_u8 *data, fadal_net_u32 length) {
    while (length != 0U) { fadal_net_u32 n=64U-c->block_length; if (n>length) n=length; for (fadal_net_u32 i=0;i<n;i++) c->block[c->block_length+i]=data[i]; c->block_length+=n; data+=n; length-=n; c->total_low+=n*8U; if (c->total_low < n*8U) c->total_high++; if (c->block_length==64U) { transform(c,c->block); c->block_length=0; } }
}

void fadal_sha256_final(fadal_sha256_context *c, fadal_net_u8 digest[32]) {
    fadal_net_u32 i=c->block_length; c->block[i++]=0x80U; while (i<56U) c->block[i++]=0; if (i>56U) { while (i<64U) c->block[i++]=0; transform(c,c->block); i=0; while (i<56U) c->block[i++]=0; }
    c->block[56]=(fadal_net_u8)(c->total_high>>24); c->block[57]=(fadal_net_u8)(c->total_high>>16); c->block[58]=(fadal_net_u8)(c->total_high>>8); c->block[59]=(fadal_net_u8)c->total_high;
    c->block[60]=(fadal_net_u8)(c->total_low>>24); c->block[61]=(fadal_net_u8)(c->total_low>>16); c->block[62]=(fadal_net_u8)(c->total_low>>8); c->block[63]=(fadal_net_u8)c->total_low; transform(c,c->block);
    for (i=0;i<8;i++) putbe32(digest+i*4,c->state[i]);
}

void fadal_hmac_sha256(const fadal_net_u8 *key, fadal_net_u32 key_length, const fadal_net_u8 *message, fadal_net_u32 message_length, fadal_net_u8 digest[32]) {
    fadal_net_u8 k0[64], inner[32]; fadal_sha256_context c; fadal_net_u32 i; for(i=0;i<64;i++) k0[i]=0; if(key_length>64U){fadal_sha256_init(&c);fadal_sha256_update(&c,key,key_length);fadal_sha256_final(&c,k0);key_length=32U;} else for(i=0;i<key_length;i++) k0[i]=key[i]; for(i=0;i<64;i++) k0[i]^=0x36U; fadal_sha256_init(&c);fadal_sha256_update(&c,k0,64);fadal_sha256_update(&c,message,message_length);fadal_sha256_final(&c,inner); for(i=0;i<64;i++) k0[i]^=(0x36U^0x5cU); fadal_sha256_init(&c);fadal_sha256_update(&c,k0,64);fadal_sha256_update(&c,inner,32);fadal_sha256_final(&c,digest);
}

fadal_net_u32 fadal_hkdf_sha256_extract(const fadal_net_u8 *salt, fadal_net_u32 salt_length, const fadal_net_u8 *ikm, fadal_net_u32 ikm_length, fadal_net_u8 prk[32]) { static const fadal_net_u8 zero[32]={0}; if(salt==0 || salt_length==0U){salt=zero;salt_length=32U;} if(ikm==0 && ikm_length!=0U) return 1U; fadal_hmac_sha256(salt,salt_length,ikm,ikm_length,prk); return 0U; }

fadal_net_u32 fadal_hkdf_sha256_expand(const fadal_net_u8 prk[32], const fadal_net_u8 *info, fadal_net_u32 info_length, fadal_net_u8 *output, fadal_net_u32 output_length) { fadal_net_u8 t[32],msg[32+255+1]; fadal_net_u32 n=(output_length+31U)/32U,previous=0,offset=0,i,j; if(prk==0 || output==0 || info_length>255U || n>255U) return 1U; for(i=1;i<=n;i++){for(j=0;j<previous;j++)msg[j]=t[j];for(j=0;j<info_length;j++)msg[previous+j]=info[j];msg[previous+info_length]=(fadal_net_u8)i;fadal_hmac_sha256(prk,32,msg,previous+info_length+1U,t);previous=32U;for(j=0;j<32U && offset<output_length;j++)output[offset++]=t[j];} return 0U; }
