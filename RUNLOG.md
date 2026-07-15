# Experiment Log: The Flaky Network

**Run 1: Baseline Test**
* Profile: `profiles/A.json`
* Delay: 40 ms
* Miss Rate: 7.47%
* Overhead: 1.02x
* Result: INVALID
* Notes: Ran the unedited baseline code. Failed because the naive implementation drops every lost packet, exceeding the 1.00% deadline miss cap.

**Run 2: Forward Error Correction (100% Redundancy)**
* Profile: `profiles/A.json`
* Delay: 60 ms
* Miss Rate: 0.27%
* Overhead: 2.02x
* Result: INVALID
* Notes: Implemented FEC by buffering frame `i-1` and appending it to frame `i` (increasing packet size to 324 bytes). This successfully recovered dropped packets and dropped the miss rate well below the cap, but failed due to exceeding the 2.00x strict bandwidth limit.

**Run 3: Selective FEC (Bandwidth Optimization)**
* Profile: `profiles/A.json`
* Delay: 60 ms
* Miss Rate: 0.53%
* Overhead: 1.90x
* Result: VALID
* Notes: Implemented a skip mechanic to selectively drop the redundancy on every 8th packet (`seq % 8 == 0`). This successfully reduced the bandwidth overhead to 1.90x while keeping the miss rate safely under 1.00%. 

**Run 4: Delay Optimization (Profile A Floor)**
* Profile: `profiles/A.json`
* Delay: 50 ms
* Miss Rate: 1.00%
* Overhead: 1.90x
* Result: VALID
* Notes: Shrunk the delay aggressively to maximize the score. 50 ms represents the absolute floor for Profile A, hitting exactly the 1.00% cap.

**Run 5: Stress Test on Profile B**
* Profile: `profiles/B.json`
* Delay: 50 ms
* Miss Rate: 50.00%
* Overhead: 1.90x
* Result: INVALID
* Notes: Profile B exhibits significantly higher network jitter. The 50 ms delay caused half of the packets to miss the strict playout deadline due to late arrivals. 

**Run 6: Jitter Buffer Calibration**
* Profile: `profiles/B.json`
* Delay: 100 ms
* Miss Rate: 1.07%
* Overhead: 1.90x
* Result: INVALID
* Notes: Doubled the delay to accommodate Profile B's jitter. Much better, but missed the cap by exactly 0.07%.

**Run 7: Final Optimization (Locked Delay)**
* Profile: `profiles/B.json`
* Delay: 101 ms
* Miss Rate: 0.87%
* Overhead: 1.90x
* Result: VALID
* Notes: Incrementally increased the delay to find the absolute minimum floor for Profile B. Locked in 101 ms as the final submitted delay for grading.