# Packet Anatomy & Validation Inside `packet_endpoint`
*Cấu trúc gói tin trên dây và bước kiểm tra trong `packet_endpoint`*

```mermaid
flowchart LR
    subgraph WIRE["On the Wire: COBS( ... ) || 0x00"]
        HDR["12B Header\nversion | opcode | seq\nframe_id | len | rsv=0"]
        PL["Payload\n0..520 B\n(I/Q chunks <= 512 B)"]
        CRC["4B CRC32\n(ISO-HDLC)"]
        DELIM["0x00\nEnd Marker"]
        HDR --- PL --- CRC --- DELIM
    end

    WIRE --> DEC["cobs_dec + crc32"] --> CHK{"Valid?\n16<=L<=536, CRC OK,\nver=1, rsv=0, <10ms"}
    CHK -->|"Yes"| OK["req_valid -> frame_ctrl"]
    CHK -->|"No"| DROP["Drop packet\nerr_pulse -> link_errors++"]
```
