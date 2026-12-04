#ifndef FADAL_FNET_H
#define FADAL_FNET_H

typedef unsigned char fnet_u8;
typedef unsigned short fnet_u16;
typedef unsigned int fnet_u32;

enum fnet_firewall_mode {
    FNET_FIREWALL_AUDIT_ONLY = 0,
    FNET_FIREWALL_NATIVE_ENFORCEMENT = 1
};

enum fnet_firewall_direction {
    FNET_FIREWALL_INGRESS = 0,
    FNET_FIREWALL_EGRESS = 1
};

enum fnet_firewall_action {
    FNET_FIREWALL_ALLOW = 0,
    FNET_FIREWALL_DENY = 1
};

#define FNET_FIREWALL_MAX_RULES 4

typedef struct {
    fnet_u8 direction;
    fnet_u8 protocol;
    fnet_u8 action;
    fnet_u8 reserved;
    fnet_u32 local_ip;
    fnet_u32 local_ip_mask;
    fnet_u32 remote_ip;
    fnet_u32 remote_ip_mask;
    fnet_u16 local_port;
    fnet_u16 remote_port;
} fnet_firewall_rule;

typedef struct {
    fnet_u8 ready;
    fnet_u8 dhcp_bound;
    fnet_u8 firewall_mode;
    fnet_u8 reserved;
    fnet_u32 local_ip;
    fnet_u32 gateway_ip;
    fnet_u32 netmask;
    fnet_u32 dns_server_ip;
    fnet_u32 ipv4_rx_count;
    fnet_u32 ipv4_drop_count;
    fnet_u32 firewall_audit_count;
    fnet_u32 firewall_denied_count;
    fnet_u8 firewall_rule_count;
    fnet_u8 firewall_match_count;
    fnet_u8 firewall_reserved[2];
} fnet_network_status;

typedef struct {
    fnet_u8 header[4];
    fnet_u8 header_bytes;
    fnet_u8 active;
    fnet_u8 failed;
    fnet_u8 first_ref_bytes;
    fnet_u8 first_ref_line[41];
    fnet_u16 payload_remaining;
} fnet_git_pktline_reader;

fnet_u8 fnet_init(void);
fnet_u8 fnet_get_status(fnet_network_status *status);
fnet_u8 fnet_firewall_get_rule(fnet_u8 index, fnet_firewall_rule *rule);
fnet_u8 fnet_self_test(void);
fnet_u32 fnet_arp_probe(fnet_u32 target_ip);
/* 0=unavailable, 1=request transmitted/no reply, 2=valid ARP reply cached. */
fnet_u8 fnet_arp_probe_wait(fnet_u32 target_ip);
fnet_u8 fnet_arp_receive(const fnet_u8 *frame, fnet_u32 length);
fnet_u8 fnet_arp_lookup(fnet_u32 ip, fnet_u8 *mac);
fnet_u8 fnet_ipv4_receive(const fnet_u8 *frame, fnet_u32 length);
fnet_u8 fnet_ipv4_route(fnet_u32 destination, fnet_u32 *next_hop, fnet_u8 *mac);
fnet_u8 fnet_udp_bind(fnet_u16 port);
fnet_u16 fnet_udp_read(fnet_u16 port, fnet_u8 *payload, fnet_u16 capacity,
                       fnet_u32 *source_ip, fnet_u16 *source_port);
fnet_u8 fnet_udp_receive(const fnet_u8 *frame, fnet_u32 length);
fnet_u32 fnet_udp_send(fnet_u32 destination_ip, fnet_u16 source_port,
                       fnet_u16 destination_port, const fnet_u8 *payload,
                       fnet_u16 payload_length);
fnet_u8 fnet_tcp_connect(fnet_u32 destination_ip, fnet_u16 destination_port,
                         fnet_u16 local_port);
fnet_u8 fnet_tcp_receive(const fnet_u8 *frame, fnet_u32 length);
fnet_u8 fnet_tcp_state(void);
fnet_u16 fnet_tcp_read(fnet_u8 *payload, fnet_u16 capacity);
fnet_u32 fnet_tcp_write(const fnet_u8 *payload, fnet_u16 length);
fnet_u16 fnet_git_build_upload_pack_request(const fnet_u8 *path, const fnet_u8 *host,
                                            fnet_u8 *output, fnet_u16 capacity);
fnet_u16 fnet_git_pktline_length(const fnet_u8 *packet, fnet_u16 length);
fnet_u8 fnet_git_parse_advertisement(const fnet_u8 *packet, fnet_u16 length, fnet_u8 *head_oid);
void fnet_git_pktline_reader_init(fnet_git_pktline_reader *reader);
fnet_u8 fnet_git_pktline_reader_feed(fnet_git_pktline_reader *reader,
                                    const fnet_u8 *data, fnet_u16 length,
                                    fnet_u16 *consumed, fnet_u8 head_oid[40]);
fnet_u8 fnet_git_clone_start(fnet_u32 remote_ip, const fnet_u8 *host, const fnet_u8 *path);
fnet_u8 fnet_git_clone_poll(void);
fnet_u8 fnet_git_clone_state(void);
fnet_u32 fnet_dhcp_discover(void);
fnet_u8 fnet_dhcp_receive(const fnet_u8 *frame, fnet_u32 length);
fnet_u8 fnet_dhcp_is_bound(void);
fnet_u32 fnet_dhcp_dns_server(void);
fnet_u32 fnet_poll(void);
fnet_u16 fnet_ipv4_checksum(const fnet_u8 *header, fnet_u32 length);
fnet_u8 fnet_is_ready(void);

#endif
