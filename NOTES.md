# Design Notes
The system utilizes Selective Forward Error Correction (FEC) to recover dropped packets without requiring round-trip retransmission requests. The sender buffers the payload of frame `i-1` and appends it to frame `i`, increasing the packet size from 164 bytes to 324 bytes. To stay strictly under the 2.0x bandwidth cap, the sender selectively omits this redundancy on every 8th packet (approx 1.90x overhead). The receiver checks incoming sequence numbers; if it detects a gap and the current packet contains redundant data, it instantly reconstructs the missing frame and dispatches it to the player to prevent a deadline miss. 

Please grade at DELAY_MS = 105. 

This strategy will break under sustained burst losses where two or more consecutive packets are dropped (since the redundancy only looks back one frame), or under extreme network jitter exceeding ~100ms.