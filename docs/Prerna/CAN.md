# CAN (Controller Area Network) 

**Sources:** FastBit Embedded Brain Academy (STM32 / CAN course) Â· ST **RM0090** (STM32F405/407/415/417 reference manual, bxCAN chapter)

## 1. What is CAN and why was it created

- CAN stands for **Controller Area Network**.
- It was developed by the German company **Robert Bosch GmbH** in the **late 1980s** for the **automotive industry**.
- Before CAN, every function in a car (lights, windows, engine sensors, brakes) needed its own bundle of wires. Wiring harnesses became heavy, expensive and unreliable.
- CAN replaced this with **one shared two-wire bus** on which every electronic control unit (ECU) can talk to every other ECU.
- It is a **multi-master, serial, message-based** protocol: any node can start a transmission when the bus is free.
- Speed is up to **1 Mbit/s** (Classical CAN).
- It is standardised as **ISO 11898**.
- Today CAN is used far beyond cars: industrial automation, medical equipment, robotics, elevators, aircraft, agricultural machines, and automotive subsystems such as **Electric Power Steering (EPS)**, ABS, airbags, BMS.

**CAN in the layered model**

| Layer | What it does | Standard |
|---|---|---|
| Application | Defines what the messages mean (CANopen, J1939, UDS or your own) | â€“ |
| Data link | Framing, arbitration, CRC, ACK, error handling, filtering | ISO 11898-1 |
| Physical | Voltage levels, transceiver, wiring, termination | ISO 11898-2 |

The CAN **controller** (inside the MCU) implements the data-link layer. The **transceiver** chip implements the physical layer.

---

## 2. Key features

| Feature | Explanation |
|---|---|
| **Low cost** | Only two wires and a cheap transceiver; the controller is already inside most MCUs |
| **Extreme robustness** | Differential signalling plus strict error checking, works near motors and ignition systems |
| **High data rate** | Up to 1 Mbit/s |
| **Reliability** | CRC, ACK, bit monitoring, bit stuffing and form checks catch almost every error |
| **Automatic re-transmission** | If a frame is lost or corrupted, hardware sends it again (this must be enabled in the peripheral) |
| **Functional addressing** | Frames carry **no source or destination address**. They carry an **identifier** that describes *what* the data is, and also its **priority** |
| **Fault confinement** | A node that keeps producing errors switches itself off the bus automatically |


**CAN compared with other serial buses**

| | UART | SPI | IÂ²C | **CAN** |
|---|---|---|---|---|
| Number of wires | 2 | 4 or more | 2 | **2 (differential pair)** |
| Masters | point to point | one | many | **many** |
| How a receiver is chosen | fixed wiring | chip select | 7-bit address | **message identifier + filter** |
| Noise immunity | low | low | low | **very high** |
| Distance | short | very short | short | **up to ~1 km at low speed** |
| Built-in error detection | parity only | none | ACK | **CRC, ACK, stuffing, form, bit monitoring** |
| Priority handling | â€“ | â€“ | â€“ | **yes (arbitration)** |

---

## 3. How CAN communication works (broadcast model)

- CAN is a **broadcast** network. When a node transmits, **every node on the bus hears it**.
- There is **no way to send a frame to one specific node**. The sender does not know (or care) who will use the data.
- Each receiving node uses its **acceptance filter** to decide whether the frame is relevant. If it is not, hardware drops it without bothering the CPU.
- The standard describes a network that links all nodes. There **may or may not** be a central node.

Example: the engine ECU sends "engine speed" with identifier `0x244` every 10 ms. The dashboard and the transmission ECU both have `0x244` in their filters, so both accept it. The door-lock ECU does not, so it ignores it.

---

## 4. CAN node and bus wiring

A CAN node has three parts: **MCU with CAN controller â†’ CAN transceiver â†’ the two bus wires**.

![CAN node](images/can_node.png)

- **CAN_TX and CAN_RX** are **single-ended** logic signals (0 V / 3.3 V). They connect the MCU to the transceiver only. They are **not** suitable for communicating over a long cable.
- **CANH and CANL** are the **differential** signals produced by the transceiver. These are what travel on the bus.
- Common transceivers: **TJA1050** and **MCP2551** (5 V), **SN65HVD230** and **TJA1051T/3** (3.3 V friendly).

### Bus topology and termination

![Bus topology](images/bus_topology.png)

- The bus is a **linear** line (not a star).
- A **120 Î© resistor must be connected across CANH and CANL at each of the two ends** of the bus. Nowhere else.
- Reason: the cable behaves like a transmission line. Without matching resistors, signals reflect from the open ends and corrupt the bits.
- Keep branches (stubs) as short as possible and use a **twisted pair** cable.

| Bit rate | Maximum bus length |
|---|---|
| 1 Mbit/s | 40 m |
| 500 kbit/s | 100 m |
| 250 kbit/s | 250 m |
| 125 kbit/s | 500 m |
| 50 kbit/s | 1000 m |

---

## 5. Single-ended vs differential signals

- **Single-ended signal:** one wire carries the voltage, measured against ground. Any noise that gets onto the wire changes the value directly.
- **Differential signal:** two wires carry opposite voltages. The receiver measures only the **difference** (CANH âˆ’ CANL). Electrical noise from motors or sparks couples **equally into both wires** (especially when they are twisted), so it cancels when subtracted.

![Single-ended vs differential](images/single_vs_differential.png)
![Single-ended vs differential](images/Single_Differential.png)

This is the main reason CAN is trusted in cars: the same noise that would flip a bit on a UART line has no effect on the CAN receiver.

---

## 6. Dominant and recessive states

CAN does not talk about "high" and "low" voltages. It uses two *bus states*:

| Logic value | State | CANH | CANL | CANH âˆ’ CANL |
|---|---|---|---|---|
| **1** | **Recessive** | 2.5 V | 2.5 V | â‰ˆ 0 V |
| **0** | **Dominant** | 3.5 V | 1.5 V | â‰ˆ 2 V |

![Dominant and recessive](images/dominant_recessive.png)

When two nodes drive the bus at the same moment the result is a **wired-AND**:

| Node A \ Node B | **Dominant** | **Recessive** |
|---|:---:|:---:|
| **Dominant** | Dominant | Dominant |
| **Recessive** | Dominant | **Recessive** |

> **Dominant always wins.** If node A sends *recessive* but reads back *dominant*, it knows another node is also transmitting with a higher priority, so it **backs off**. This is the basis of arbitration.

---

## 7. CAN message (frame) types

| Frame | Purpose |
|---|---|
| **Data frame** | Carries 0â€“8 bytes of data from one node to the network. The most common frame |
| **Remote frame** | Asks another node to send the data frame with the same identifier |
| **Error frame** | Sent by any node that detects an error; tells everybody to discard the current frame |
| **Overload frame** | Asks for an extra delay between two frames (rarely used by modern controllers) |

---

## 8. Data frame in detail

### 8.1 Standard data frame (11-bit identifier)

![Standard data frame](images/frame_standard.png)

| Field | Size | Explanation |
|---|---|---|
| **SOF** (Start of Frame) | 1 bit | Always **dominant**. Marks the beginning of a frame and **synchronises** every node on the bus |
| **Identifier** | 11 bits | Says what the message is **and sets its priority**. A **lower binary value = higher priority** |
| **RTR** (Remote Transmission Request) | 1 bit | **Dominant for a data frame**, recessive for a remote frame |
| **IDE** (Identifier Extension) | 1 bit | **Dominant = standard frame (11-bit ID)**, recessive = extended frame (29-bit ID) |
| **r0** | 1 bit | Reserved |
| **DLC** (Data Length Code) | 4 bits | Number of data bytes (0 to 8) |
| **Data field** | 0â€“8 bytes | The payload |
| **CRC sequence** | 15 bits | Checksum calculated over SOF, arbitration, control and data fields (polynomial `0x4599`) |
| **CRC delimiter** | 1 bit | Always recessive |
| **ACK slot** | 1 bit | Transmitter sends **recessive**; every receiver that got the frame with a **valid CRC** overwrites it with **dominant** |
| **ACK delimiter** | 1 bit | Always recessive |
| **EOF** (End of Frame) | 7 bits | Seven recessive bits |
| **IFS** (Inter-Frame Space) | 3 bits | Three recessive bits before the next frame may start |

**Grouping used in the specification**
- **Arbitration field** = Identifier + RTR (12 bits)
- **Control field** = IDE + r0 + DLC (6 bits)
- **CRC field** = CRC sequence + delimiter (16 bits)
- **ACK field** = ACK slot + delimiter (2 bits)

### 8.2 Important facts about the ACK bit

- The ACK slot is set dominant by **any** receiver that received the frame correctly. The transmitter only learns that *at least one node* got it. **ACK does not guarantee that the intended receiver got the message.**
- If there is **only one node on the bus**, nobody can set ACK dominant. The transmitter sees an **ACK error** and **re-transmits again and again**.
- That is why you always need a second node (or loop-back mode) for testing.

### 8.3 Extended data frame (29-bit identifier)

![Extended data frame](images/frame_extended.png)

The 29-bit identifier is split into an 11-bit **base ID** and an 18-bit **extended ID**. Two extra bits appear:

- **SRR** (Substitute Remote Request): sits where RTR used to be; sent recessive.
- **IDE** is **recessive** to announce the extended format.

---

## 9. Remote frame

- Used for a **request / response** model: node A asks "please send me the data for identifier X".
- Has **no data field**. RTR is **recessive**.
- The DLC in a remote frame states how many bytes are being requested.
- The node that owns that identifier answers with a normal **data frame** with the same identifier.
- If a data frame and a remote frame with the same ID start at the same time, the data frame wins (its RTR bit is dominant).

---

## 10. Bit stuffing

CAN has **no separate clock wire**, so receivers must stay synchronised using the edges of the data. A long run of identical bits would have no edges, so the transmitter **inserts one opposite bit after every five identical bits**.

![Bit stuffing](images/bit_stuffing.png)

- Stuffing is applied from **SOF up to the end of the CRC sequence**.
- The receiver automatically removes the stuffed bits.
- If a receiver sees **six identical bits** in a row inside that region, something is wrong: **stuff error**.

---

## 11. Standard CAN vs Extended CAN

| | **Standard CAN (version 2.0A)** | **Extended CAN (version 2.0B)** |
|---|---|---|
| Identifier length | **11 bits** (2048 different IDs) | **29 bits** (about 536 million IDs) |
| IDE bit | dominant | recessive |
| Extra bit | â€“ | SRR |

- A **2.0B controller sends and receives both formats**.
- The **IDE bit** is what tells a receiver which format it is looking at.
- If a standard and an extended frame have the same 11 base bits, the **standard frame wins** arbitration (its IDE bit is dominant).

---

## 12. Bus access and arbitration

CAN nodes monitor the bus and wait until it is available before transmitting. If multiple nodes begin transmitting together, they use bitwise arbitration to determine which message has priority. The arbitration process is non-destructive: the winning frame continues without being corrupted.

**How arbitration works, step by step**
1. Several nodes see the bus idle and start together (all send SOF).
2. They send their identifier bits, most-significant bit first, and simultaneously **read back** the bus.
3. As long as a node reads the same bit it sent, it continues.
4. If a node sends **recessive (1)** but reads **dominant (0)**, it has **lost arbitration**. It immediately stops transmitting and becomes a receiver of the winning frame.
5. The winner never notices the collision. Its frame is **not corrupted and no time is wasted**.
6. The losers automatically retry when the bus becomes idle again.

![Arbitration](images/arbitration.png)

In the figure, node C loses at ID7 and node B loses at the very last ID bit. Node A (the lowest ID, `0x65A`) completes its frame.

> **Design rule:** give the **smallest identifiers to the most important messages** (e.g. brake and steering commands) and larger identifiers to diagnostics and logging.

---

## 13. CAN bit timing

Because CAN has no clock line, every node must agree exactly on **how long one bit lasts** and **when inside the bit to sample the bus**. The CAN bit is divided into four segments. Each segment is built from a whole number of **time quanta (tq)**. A time quantum is the smallest unit of time in CAN.

![Bit timing](images/bit_timing.png)

| Segment | Purpose |
|---|---|
| **SYNC_SEG** | Edges of the signal are expected here. Always **1 tq** |
| **PROP_SEG** (propagation) | Compensates the physical delay of the signal along the bus and through the transceivers |
| **PHASE_SEG1** | Can be **lengthened** during re-synchronisation |
| **PHASE_SEG2** | Can be **shortened** during re-synchronisation |
| **SJW** (Synchronisation Jump Width) | The maximum number of tq by which PHASE_SEG1 may be lengthened or PHASE_SEG2 shortened |

- The **sample point** is the end of PHASE_SEG1 (the moment the bit value is read).
- On the STM32 **PROP_SEG and PHASE_SEG1 are merged into one setting called BS1** (Time Segment 1). PHASE_SEG2 is **BS2**.

### Formulas

```
tq             = Prescaler / f_APB1
Bit time       = (1 + BS1 + BS2) x tq
Baud rate      = 1 / Bit time = f_APB1 / ( Prescaler x (1 + BS1 + BS2) )
Sample point   = (1 + BS1) / (1 + BS1 + BS2)       (aim for 80 % to 87.5 %)
```

### Trade-offs

- **Longer bit duration** â†’ fewer transmission errors, but lower throughput.
- **Shorter bit duration** â†’ higher throughput, but more transmission errors (less margin for propagation delay and oscillator tolerance).
- All nodes on the bus **must be configured for the same bit rate** and a similar sample point.
- Use the calculator at <http://www.bittiming.can-wiki.info/> to get valid combinations.

---

## 14. Error handling

CAN detects errors in **five** ways:

| Error | Detected by | Cause |
|---|---|---|
| **Bit error** | Transmitter | A transmitted bit is read back differently (outside arbitration and ACK) |
| **Stuff error** | Receiver | Six equal bits in a row |
| **CRC error** | Receiver | Calculated CRC differs from the received CRC |
| **Form error** | Receiver | A fixed-format field (delimiters, EOF) contains an illegal value |
| **ACK error** | Transmitter | No receiver set the ACK slot dominant |

When a node detects an error, it transmits an error flag. An error-active node sends an active error flag consisting of six dominant bits. An error-passive node sends a passive error flag consisting of six recessive bits. Other nodes detect the error and discard the affected frame.

Every node keeps a **Transmit Error Counter (TEC)** and a **Receive Error Counter (REC)**:

![Error states](images/error_states.png)

| State | Condition | Behaviour |
|---|---|---|
| **Error Active** | TEC and REC â‰¤ 127 | Normal operation. Sends *active* error flags |
| **Error Passive** | TEC or REC > 127 | Still communicates but sends only *passive* (recessive) error flags and waits an extra 8 bits after transmitting |
| **Bus-Off** | TEC > 255 | The node disconnects itself from the bus. It can recover after 128 Ã— 11 recessive bits (automatic with the ABOM option) |

This **fault confinement** means one broken node cannot jam the whole bus forever.

---

# PART 2 â€” STM32 bxCAN

## 15. bxCAN features

**bxCAN = Basic Extended CAN.** It is the CAN controller used in STM32F1, F2, F4, L4 and others. (Newer families such as G4 and H7 use FDCAN instead.)

| Feature | STM32F407 |
|---|---|
| Number of controllers | **2: CAN1 (master) and CAN2 (slave)** |
| Protocol | CAN 2.0A and 2.0B Active |
| Bit rate | up to **1 Mbit/s** |
| Transmit mailboxes | **3** |
| Receive FIFOs | **2**, each **3 messages deep** |
| Filter banks | **28**, shared between CAN1 and CAN2 |
| Time-triggered mode | supported |
| Extras | auto re-transmission, auto bus-off recovery, auto wake-up, test modes |

Important points:
- **CAN1 is the master** and manages the filter banks. **CAN2 is the slave and has no direct access to the SRAM** that holds the filters, so the **CAN1 peripheral clock must be enabled even if you only use CAN2**.
- Both controllers support CAN 2.0A and 2.0B.
- Typical pins (STM32F407, alternate function AF9):
  - CAN1: **PA11 = RX, PA12 = TX** (alternatives PB8/PB9, PD0/PD1)
  - CAN2: **PB12 = RX, PB13 = TX** (alternatives PB5/PB6)

---

## 16. bxCAN block diagram

![bxCAN block diagram](images/bxcan_block_diagram.png)
![bxCAN block diagram](images/bxCAN_BD.png)

Reading the diagram:
- **Outgoing path:** firmware writes a frame into one of the three **Tx mailboxes**; the **scheduler** picks the next one; the **CAN core** adds stuffing, CRC and handles arbitration, then drives **CAN_TX**.
- **Incoming path:** the core receives bits from **CAN_RX**, checks them, and hands the frame to the **acceptance filters**; accepted frames are stored in **Rx FIFO 0 or 1**, where the CPU reads them.
- The **control/status registers** configure everything (modes, bit timing, interrupts) and report errors.

---

## 17. bxCAN test modes

Test modes let you check firmware **without** a working bus.

![Test modes](images/bxCAN_TM.png)

**1) Silent mode**
- The CAN_TX pin is **held recessive**; the node never drives the bus.
- It can still **receive valid frames** from the bus.
- It does not even set the ACK bit, so it does **not change the state of the bus**.
- Use: a **bus sniffer / monitor**.

**2) Loop-back mode**
- The node **transmits** frames normally on CAN_TX.
- The transmitted frames are **looped back internally to the receiver**, so the node receives its own messages.
- It **ignores the CAN_RX pin** (does not listen to the bus).
- Use: **self-test** of firmware (a single board is enough).

**3) Silent + Loop-back mode**
- The controller is **completely disconnected from the bus**: it neither transmits nor listens.
- CAN_TX is held recessive, and the transmitted frames are looped to the receiver.
- Use: a self-test that cannot disturb a live bus.

| Mode | Drives bus | Listens to bus | Receives own frames |
|---|:---:|:---:|:---:|
| Normal | yes | yes | no |
| Silent | no | yes | no |
| Loop back | yes | no | yes |
| Silent + Loop back | no | no | yes |

---

## 18. bxCAN operating modes

![Operating modes](images/operating_modes.png)

| Mode | Meaning |
|---|---|
| **Sleep** | State after reset; lowest power. Registers cannot be configured |
| **Initialization** | **No transmission or reception.** Bit timing, options and filters are configured here |
| **Normal** | The node takes part in bus communication |

- After an MCU reset the peripheral is in **Sleep** mode. To configure it, it must be moved to **Initialization**: request it with **INRQ = 1** and clear **SLEEP**. Wait until the hardware confirms (`INAK` flag).
- To go to **Normal** mode, clear **INRQ**. The controller then **synchronises with the bus by waiting for 11 consecutive recessive bits** (bus idle) before it starts to participate.
- In HAL:
  - `HAL_CAN_Init()` takes the peripheral out of sleep, enters initialization and applies your configuration.
  - **`HAL_CAN_Start()`** moves it from **Initialization to Normal** mode.
  - `HAL_CAN_Stop()` goes back to Initialization (needed to change filters in some cases).
- You must check the corresponding status flags (INAK / SLAK) to be sure a mode change really happened.

---

## 19. bxCAN transmit path

![Transmit mailbox states](images/CAN_TX_RX.png)

- Three **transmit mailboxes** are given to the software for preparing messages.
- To send a frame:
  1. Pick an **empty** mailbox (`TME` flag = 1).
  2. Write the **identifier** (and IDE, RTR), the **DLC** and the **data**.
  3. Set the **TXRQ** bit to request transmission.
- Right after TXRQ the mailbox is **pending** and waits to become the **highest-priority** pending mailbox.
- The **transmit scheduler** chooses the mailbox to send first:
  - by default, the one with the **lowest identifier**;
  - or in the order the requests were made, if the **TXFP** bit is set (FIFO priority).
- The frame is actually sent when the **bus becomes idle**.
- After a successful transmission the mailbox becomes **empty** again and the hardware sets **RQCP** (request completed) and **TXOK** in `CAN_TSR`.
- If it fails:
  - **ALST** is set when **arbitration was lost**;
  - **TERR** is set when a **transmission error** was detected.
  - With automatic re-transmission enabled (`NART = 0`) the mailbox goes back to pending and the frame is tried again.

![Transmit mailbox states](images/tx_mailbox_states.png)

**Bits to remember**

| Bit | Name | Meaning |
|---|---|---|
| TME | Transmit Mailbox Empty | mailbox is free |
| TXRQ | Transmission request | set by software to start sending |
| RQCP | Request completed | hardware finished handling the request |
| TXOK | Transmission OK | frame sent successfully |
| ALST | Arbitration lost | another node had higher priority |
| TERR | Transmission error | error detected during transmission |
| ABRQ | Abort request | software cancels a pending mailbox |
| NART | No automatic retransmission | (in `CAN_MCR`) set to **disable** retries |

---

## 20. bxCAN receive path

- Each CAN controller has **two receive FIFOs** (FIFO 0 and FIFO 1).
- Each FIFO can hold **three complete messages**.
- The FIFOs are **managed completely by hardware**.
- Every frame on the bus is first compared with the **filters**. Rejected frames are **discarded in hardware** and never reach the CPU. Accepted frames go to the FIFO selected for that filter bank.
- When a message is stored, the **FMP** (FIFO Message Pending) counter increases and an interrupt can be generated.
- Software reads the **oldest** message, then **releases** the FIFO output mailbox (**RFOM** bit; HAL does this inside `HAL_CAN_GetRxMessage()`), which lets the next message move forward.
- If the FIFO is full (three messages) and another frame arrives, an **overrun (FOVR)** occurs. Depending on the **RFLM** (FIFO locked) setting, either the new or the oldest message is lost.

![Receive path](images/rx_path.png)

**Why filtering is useful:** a busy CAN bus can have thousands of frames per second. Without filters the CPU would have to read every one of them. Hardware filters let only the relevant frames through, which **saves CPU overhead**.

---

## 21. Acceptance filtering

![can_filter_banks](images/CAN_Filter_Banks.png)

- There are **28 filter banks** shared between CAN1 (master) and CAN2 (slave). In the HAL structure the field `SlaveStartFilterBank` says where the slave's banks begin (for example 14 means banks 0â€“13 for CAN1 and 14â€“27 for CAN2).
- Each filter bank has **two 32-bit registers** (FR1 and FR2).
- A bank is configured in two ways:
  - **Scale:** 32-bit or 16-bit
  - **Mode:** **mask** mode or **list** mode

| Scale | Mode | What one bank holds |
|---|---|---|
| 32-bit | Mask | **1** filter (identifier + mask) |
| 32-bit | List | **2** identifiers |
| 16-bit | Mask | **2** filters (identifier + mask each) |
| 16-bit | List | **4** identifiers |

### 21.1 Register layout (32-bit scale)

![Filter register layout](images/filter_register_layout.png)

A standard 11-bit identifier is stored in the **top 11 bits** (bits 31 to 21). In the HAL structure the 32-bit register is given as two 16-bit halves.

### 21.2 Mask mode and list mode

![Mask and list modes](images/filter_mask_list.png)

**Mask mode**
- **Register 1 acts as the identifier register, register 2 acts as the mask register.**
- A **1** in the mask means "this bit of the incoming ID **must match** the identifier register". A **0** means "don't care".
- Accept if `(incoming & mask) == (identifier & mask)`.
![Mask mode](images/CAN_MaskMode.png)

**List (ID) mode**
- **Both registers act as identifier registers.** A frame is accepted only if it **exactly matches** one of them.
![list Mode](images/CAN_ListMode.png)

### 21.3 Worked examples

Six typical rules and how to program them (32-bit scale):

| # | Rule | Mode | Registers | `FilterIdHigh` | `FilterMaskIdHigh` | Low halves |
|---|---|---|---|---|---|---|
| 1 | Accept only if the **top 3 bits of the standard ID are 1** (`111xxxxxxxx`) | Mask | ID `0x700`, mask `0x700` | `0x700 << 5 = 0xE000` | `0xE000` | 0 |
| 2 | Accept only if the **top 3 bits are 0 and the last 2 bits are 1** | Mask | ID `0x003`, mask `0x703` | `0x003 << 5 = 0x0060` | `0x703 << 5 = 0xE060` | 0 |
| 3 | Accept only ID **`0x65D` or `0x651`** | List | ID1 `0x65D`, ID2 `0x651` | `0x65D << 5 = 0xCBA0` | `0x651 << 5 = 0xCA20` (second ID) | 0 |
| 4 | Accept **only remote frames** | Mask | RTR must be 1 | 0 | 0 | `FilterIdLow = 0x0002`, `FilterMaskIdLow = 0x0002` |
| 5 | Accept **only extended-ID frames** | Mask | IDE must be 1 | 0 | 0 | `FilterIdLow = 0x0004`, `FilterMaskIdLow = 0x0004` |
| 6 | Accept **all frames** | Mask | mask = 0 | 0 | 0 | 0 |

How rule 1 works: bits 31, 30 and 29 are set to 1 in **both** the identifier and the mask register. Only those three bits are compared, so any frame whose first three ID bits are `111` passes.

How rule 3 works: in list mode the two registers are two identifiers, so only exactly `0x65D` or `0x651` match.

> If **no filter is active, no frame is received at all.** This is the most common beginner mistake.

---

## 22. bxCAN interrupts

bxCAN generates interrupts in four situations:

1. **Transmit:** a transmit request is completed (a mailbox became empty).
2. **FIFO 0:** a frame is received, or the FIFO is full, or it overran.
3. **FIFO 1:** the same events for FIFO 1.
4. **Status change / error:** error warning, error passive, bus-off, last error code, wake-up, sleep.

Each CAN controller has **four dedicated interrupt vectors**:

![Interrupts](images/interrupts.png)
![bxCAN_Interrupts](images/CAN_Interrupts.png)
| Vector | HAL notification to enable |
|---|---|
| `CANx_TX_IRQHandler` | `CAN_IT_TX_MAILBOX_EMPTY` |
| `CANx_RX0_IRQHandler` | `CAN_IT_RX_FIFO0_MSG_PENDING`, `CAN_IT_RX_FIFO0_FULL`, `CAN_IT_RX_FIFO0_OVERRUN` |
| `CANx_RX1_IRQHandler` | `CAN_IT_RX_FIFO1_MSG_PENDING`, `â€¦_FULL`, `â€¦_OVERRUN` |
| `CANx_SCE_IRQHandler` | `CAN_IT_ERROR_WARNING`, `CAN_IT_ERROR_PASSIVE`, `CAN_IT_BUSOFF`, `CAN_IT_LAST_ERROR_CODE`, `CAN_IT_ERROR`, `CAN_IT_WAKEUP`, `CAN_IT_SLEEP_ACK` |

Two steps are needed: enable the notification with `HAL_CAN_ActivateNotification()` **and** enable the IRQ line in the NVIC.

---

# PART 3 â€” IMPLEMENTATION

## 23. Hardware connection

The STM32 pins are 3.3 V logic. They **cannot** be connected to the CAN bus directly; a **transceiver** is mandatory.

| STM32 | Transceiver | Bus |
|---|---|---|
| PA12 (CAN1_TX) | TXD (D) | |
| PA11 (CAN1_RX) | RXD (R) | |
| 3V3 | VCC | |
| GND | GND | common ground with the other node |
| | CANH | CANH wire |
| | CANL | CANL wire |

---

## 24. Bit-timing calculation for STM32

**Example 1: STM32F407, APB1 = 42 MHz, target 500 kbit/s**

```
Bit time   = 1 / 500 kHz = 2 us
Choose 14 tq per bit:  tq = 2 us / 14 = 142.86 ns  ->  f_tq = 7 MHz
Prescaler  = 42 MHz / 7 MHz = 6
1 + BS1 + BS2 = 14   ->   BS1 = 11, BS2 = 2, SJW = 1
Sample point = (1 + 11) / 14 = 85.7 %
```

| Setting | Value |
|---|---|
| Prescaler | 6 |
| BS1 | 11 tq |
| BS2 | 2 tq |
| SJW | 1 tq |
| Result | 500 kbit/s, sample point 85.7 % |

**Example 2: STM32F103, APB1 = 36 MHz, 500 kbit/s**

```
Prescaler = 4  ->  f_tq = 9 MHz  ->  18 tq per bit
BS1 = 15, BS2 = 2  ->  sample point = 16/18 = 88.9 %
```



