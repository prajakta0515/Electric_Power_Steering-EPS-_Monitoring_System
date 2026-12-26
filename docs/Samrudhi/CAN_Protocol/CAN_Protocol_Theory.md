
# 1. CAN FUNDAMENTALS

## 1.1 Introduction to CAN

In modern electronic systems, several microcontrollers and electronic control units need to communicate with each other to perform different operations. For this communication to happen smoothly, a proper communication protocol is required.

One commonly used protocol for this purpose is CAN (Controller Area Network).

CAN is a serial communication protocol that allows multiple electronic devices to exchange information through a shared communication network. It was originally developed for automotive applications, where different electronic control units needed to communicate without requiring a large number of individual wires.

CAN was developed by Robert Bosch GmbH during the 1980s and introduced in 1986. It later became an international standard under the ISO 11898 family.

CAN is used in automotive systems, industrial automation, robotics, agricultural machinery, and many other embedded applications.

Instead of connecting every device separately, multiple devices can communicate using a common bus.

## 1.2 What is CAN?

CAN stands for Controller Area Network.

It is a multi-master, message-based serial communication protocol that allows multiple nodes to communicate over a common network without requiring a central host computer to control every transmission.

A device connected to a CAN network is called a node. A node may contain a microcontroller, a CAN controller, and a CAN transceiver.

Each node can transmit and receive messages depending on the requirements of the application.

CAN is called a message-based protocol because communication is organized around messages and their identifiers rather than direct source and destination addresses.

When a node sends a message, all nodes connected to the bus can observe it. Each receiving node checks the message identifier and decides whether the message is relevant to it.

### Basic CAN Network

                 CAN Node 1
                +-----------+
                | Controller|
                |    +      |
                |Transceiver|
                +-----+-----+
                      |
    CAN_H ============+========================
                      |              |
                 +----+----+    +----+----+
                 | CAN     |    | CAN     |
                 | Node 2  |    | Node 3  |
                 +---------+    +---------+
                      |              |
    CAN_L ============+==============+========

             Shared CAN Communication Bus


### 1. Multi-Master Communication

CAN follows a multi-master architecture. Any node connected to the network can attempt to transmit a message when the bus is available.

There is no need for one central controller to initiate every communication.

If multiple nodes try to transmit at the same time, CAN uses a mechanism called arbitration to decide which message gets access to the bus first.

### 2. Message-Based Communication

CAN uses messages to exchange information between nodes.

Each message contains an identifier that tells receiving nodes what type of information is being transmitted.

The identifier is also used to determine message priority during arbitration.

Unlike protocols that use destination addresses, a CAN identifier does not directly represent the destination device.

### 3. Broadcast Communication

When a node transmits a CAN message, the message is available to all nodes connected to the bus.

Each node checks the identifier and determines whether it needs to process the received information.

This makes it possible for multiple nodes to use the same transmitted information.

### 4. Priority-Based Arbitration

When multiple nodes attempt to transmit simultaneously, CAN uses bit-wise arbitration.

The message with the higher priority wins arbitration and continues transmitting.

The arbitration process does not destroy the winning message. Nodes that lose arbitration stop transmitting and can try again when the bus becomes available.

In CAN, a lower numerical identifier generally represents a higher-priority message when comparing identifiers of the same frame format.

### 5. Error Detection

CAN includes built-in mechanisms to detect communication errors.

- Cyclic Redundancy Check (CRC)
- Bit monitoring
- Bit stuffing check
- Frame format check
- Acknowledgement check

These mechanisms help nodes identify errors during message transmission.

### 6. Differential Signalling

CAN commonly uses two communication lines:

- CAN_H (CAN High)
- CAN_L (CAN Low)

Information is represented by the voltage difference between these two lines.

Using differential signalling helps reduce the effect of electrical noise that may affect both wires in a similar way.

This makes CAN suitable for electrically noisy environments.

### 7. Reliable Communication

CAN combines arbitration, error detection, acknowledgement, and error-handling mechanisms to support reliable communication.

If a node detects certain communication errors, it can signal the error to other nodes.

CAN also includes error confinement mechanisms to prevent a faulty node from continuously disturbing the network.

### 8. Efficient Use of Wiring

Multiple nodes share the same communication bus instead of requiring a separate communication connection between every pair of devices.

This helps reduce wiring complexity and the number of communication connections.

### 9. Real-Time Communication Support

CAN uses priority-based arbitration, allowing higher-priority messages to gain access to the bus before lower-priority messages.

This is useful in embedded systems where certain messages must be transmitted within specific time limits.

However, meeting real-time deadlines depends on correct network design, message priorities, bus load, and timing calculations.

### 10. Data Rate

Classical CAN supports data rates of up to 1 Mbps, depending on the network configuration and physical bus length.

Higher data rates are possible with CAN FD during its faster data phase.

## 1.4 Understanding a CAN Network and Its Parts

A CAN node contains a microcontroller, a CAN controller, and a CAN transceiver.

### 1. Microcontroller

The microcontroller executes the application program and decides what information needs to be transmitted or processed.

### 2. CAN Controller

The CAN controller handles the CAN communication protocol.

Its responsibilities include:

- Preparing CAN message frames.
- Managing message transmission.
- Handling arbitration.
- Checking received messages.
- Performing error detection.
- Managing acknowledgement and error handling.

In many microcontrollers, the CAN controller is integrated inside the microcontroller itself.

### 3. CAN Transceiver

The CAN transceiver acts as an interface between the CAN controller and the physical CAN bus.

The CAN controller works with digital logic signals, whereas the CAN bus uses differential electrical signals.

The transceiver converts signals between these two sides.

It also helps the microcontroller receive signals from the physical CAN network.

### 4. CAN_H and CAN_L

These are the two main communication lines used in a conventional high-speed CAN physical layer.

They carry differential signals that allow connected nodes to exchange information.

### 5. Termination Resistors

Termination resistors are connected at the two physical ends of a conventional high-speed CAN bus.

The commonly used termination resistance is 120 ohms at each end.

These resistors help reduce signal reflections and maintain signal quality.

### CAN Node Block Diagram

        +---------------------------+
        |       Microcontroller     |
        |                           |
        |   Application Program     |
        |            |              |
        |       CAN Controller      |
        +------------+--------------+
                     |
              Digital CAN Signals
                     |
        +------------+--------------+
        |       CAN Transceiver     |
        +------------+--------------+
                     |
                  CAN_H
                  CAN_L
                     |
              Physical CAN Bus

The microcontroller generates and processes application data. The CAN controller manages the communication protocol, and the transceiver connects the controller to the physical bus.

## 1.5 CAN Single-Ended Signals vs Differential Signals

### Single-Ended Signalling

In single-ended communication, the voltage on one signal wire is measured with respect to a common reference, usually ground.

The receiver determines whether the signal represents logic 0 or logic 1 by checking its voltage level relative to that reference.

A digital signal may use:

- Low voltage to represent logic 0.
- High voltage to represent logic 1.

Electrical noise on the signal wire can affect the voltage measured by the receiver.

### Differential Signalling

In differential communication, information is represented by the voltage difference between two signal wires.

Instead of measuring one signal against ground, the receiver compares the voltages on both wires.

In CAN, these two wires are called CAN_H and CAN_L.

If electrical noise affects both wires similarly, the voltage difference between them may remain nearly unchanged.

This is known as common-mode noise rejection.

## 1.6 Understanding CAN Differential Signals

CAN uses two wires, CAN_H and CAN_L, to transmit information through differential signalling.

The receiver observes the voltage difference between these two wires.

The voltage difference is calculated as:

Differential Voltage = CAN_H Voltage - CAN_L Voltage

CAN uses two main bus states:

1. Dominant state
2. Recessive state

### Recessive State

During the recessive state, CAN_H and CAN_L are approximately at the same voltage level.

For a typical high-speed CAN network:

- CAN_H is approximately 2.5 V.
- CAN_L is approximately 2.5 V.

Therefore, the differential voltage is approximately zero.

### Dominant State

During the dominant state, the two lines move in opposite directions.

For a typical high-speed CAN network:

- CAN_H rises to approximately 3.5 V.
- CAN_L falls to approximately 1.5 V.

Therefore, the differential voltage is approximately 2 V.

### Differential Signalling Diagram

       Dominant State             Recessive State

       CAN_H = 3.5 V              CAN_H = 2.5 V
       CAN_L = 1.5 V              CAN_L = 2.5 V

       Difference = 2 V           Difference = 0 V

The receiver identifies the bus state by measuring the voltage difference between CAN_H and CAN_L.

### Why is Differential Signalling Useful?

Suppose electrical noise affects both CAN_H and CAN_L by approximately the same amount.

Since the receiver checks the difference between the two signals, the common noise component can be cancelled to a large extent.

This improves communication reliability in electrically noisy environments.

However, differential signalling does not eliminate all electrical noise or remove the need for proper grounding, wiring, and termination.

## 1.7 CAN Dominant and Recessive Signal States

CAN uses two logical bus states:

- Dominant state represents binary 0.
- Recessive state represents binary 1.

These states are important because they determine how multiple nodes share the communication bus.

### Dominant State (Logic 0)

When a node transmits a dominant bit, it drives the bus into the dominant state.

A dominant bit overrides a recessive bit when multiple nodes transmit simultaneously.

### Recessive State (Logic 1)

When a node transmits a recessive bit, it does not force the bus into the dominant state.

If no other node transmits a dominant bit, the bus remains recessive.

### Dominant and Recessive Behaviour

Consider two nodes connected to the same CAN bus.

| Node 1 Transmits | Node 2 Transmits | Actual Bus State |
|---|---|---|
| Recessive (1) | Recessive (1) | Recessive (1) |
| Dominant (0) | Recessive (1) | Dominant (0) |
| Recessive (1) | Dominant (0) | Dominant (0) |
| Dominant (0) | Dominant (0) | Dominant (0) |

This behaviour can be summarized as:

0 + 1 = 0 (Dominant)

1 + 0 = 0 (Dominant)

1 + 1 = 1 (Recessive)

0 + 0 = 0 (Dominant)

In other words, the dominant bit always overrides the recessive bit.

This is sometimes described as a wired-AND logical behaviour.

### Why are Dominant and Recessive States Important?

This behaviour makes CAN arbitration possible.

When two nodes begin transmitting at the same time, each node monitors the actual bus state while transmitting.

If a node transmits a recessive bit but reads a dominant bit, it knows that another node is transmitting a higher-priority message.

The node then stops transmitting and waits for the bus to become available again.

This process is called bit-wise arbitration.
## 1.8 CAN Signalling Summary

CAN uses differential signalling through two communication lines called CAN_H and CAN_L.

The two important bus states are dominant and recessive.

| Parameter | Dominant | Recessive |
|---|---|---|
| Binary value | 0 | 1 |
| CAN_H voltage | Approximately 3.5 V | Approximately 2.5 V |
| CAN_L voltage | Approximately 1.5 V | Approximately 2.5 V |
| Differential voltage | Approximately 2 V | Approximately 0 V |
| Bus behaviour | Overrides recessive | Does not override dominant |


# 2. CAN FRAME FORMATS

## 2.1 Introduction to CAN Message Format

In CAN communication, information is not transmitted as a continuous stream of random bits. Instead, data is organized into structured units called frames.

A CAN frame contains different fields, and each field has a specific purpose. These fields help the receiving nodes identify the message, check its contents, and determine whether it was received correctly.

For example, when a node wants to send information to other nodes, it prepares a CAN frame containing an identifier, control information, data, and error-checking information.

CAN uses different types of frames, such as:

1. Data Frame
2. Remote Frame
3. Error Frame
4. Overload Frame

### Basic CAN Data Frame Structure

A Classical CAN Data Frame consists of the following fields:

1. Start of Frame (SOF)
2. Arbitration Field
3. Control Field
4. Data Field
5. CRC Field
6. Acknowledgement (ACK) Field
7. End of Frame (EOF)


### Diagram: CAN Data Frame Format

Transmission direction:  ─────────────────────────────────────────────►

```text
+-----+-------------+---------+----------+---------+-------+-----+
| SOF | Arbitration | Control |   Data   |   CRC   |  ACK  | EOF |
+-----+-------------+---------+----------+---------+-------+-----+
|  1  |   12 / 32   |    6    | 0-64 bits|   16    |   2   |  7  |
| bit |    bits     |  bits   |          |  bits   | bits  |bits |
+-----+-------------+---------+----------+---------+-------+-----+
```

**Field explanation:**

| Field | Purpose |
|---|---|
| SOF | Marks the beginning of a CAN frame. |
| Arbitration | Contains the identifier and arbitration-related bits. |
| Control | Contains control information, including DLC. |
| Data | Carries the actual message (0-8 bytes in Classical CAN). |
| CRC | Helps detect transmission errors. |
| ACK | Allows receiving nodes to acknowledge correct reception. |
| EOF | Marks the end of the frame. |
## 2.2 CAN Message Format: Arbitration Field

The arbitration field is one of the most important parts of a CAN frame.

It contains the message identifier and additional control bits used during arbitration.

The identifier helps nodes recognize the type of message being transmitted. It also determines the priority of the message when multiple nodes try to access the bus simultaneously.

CAN supports two identifier formats:

- Standard CAN: 11-bit identifier.
- Extended CAN: 29-bit identifier.

The arbitration field differs slightly between these two formats.

### Purpose of the Arbitration Field

The arbitration field performs two important functions:

1. Message Identification

   The identifier helps receiving nodes determine what type of information is being transmitted.

2. Message Priority

   The identifier is used during bit-wise arbitration to determine which message gets access to the bus first.

A lower numerical identifier generally represents a higher-priority message when comparing frames of the same format.

### Arbitration Field in Standard CAN

In a Standard CAN Data Frame, the arbitration field contains:

- 11-bit Identifier
- RTR (Remote Transmission Request) bit

### Arbitration Field in Extended CAN

In an Extended CAN Data Frame, the arbitration field contains:

- 11-bit Base Identifier
- SRR (Substitute Remote Request) bit
- IDE (Identifier Extension) bit
- 18-bit Extension Identifier
- RTR bit

The additional identifier bits allow Extended CAN to support a larger range of message identifiers.

## 2.3 Standard CAN vs Extended CAN

CAN supports two identifier formats: Standard CAN and Extended CAN.

The main difference between them is the length of the identifier.

### 1. Standard CAN (11-bit Identifier)

Standard CAN uses an 11-bit identifier.

Since the identifier contains 11 bits, it can represent:

2^11 = 2048 different identifier values.

The valid identifier range is:

0 to 2047 

Standard CAN is commonly used when the application does not require a large number of message identifiers.

### 2. Extended CAN (29-bit Identifier)

Extended CAN uses a 29-bit identifier.

It can represent:

2^29 = 536,870,912 different identifier values.

The valid identifier range is:

0 to 536,870,911

Extended CAN provides a much larger identifier space and is useful in systems that require many different message identifiers.

### Comparison: Standard CAN vs Extended CAN

| Parameter | Standard CAN | Extended CAN |
|---|---|---|
| Identifier length | 11 bits | 29 bits |
| Identifier range | 0-2047 | 0-536,870,911 |
| Arbitration field | Shorter | Longer |
| Frame overhead | Generally lower | Generally higher |
| Identifier capacity | 2048 values | 2^29 values |
| Common use | Applications needing fewer identifiers | Applications needing more identifiers |

### Diagram: Standard CAN Identifier – 11 Bits

```text
        11-bit Identifier
     ┌─────────────────────┐
     │  ID10 .......... ID0│
     └─────────────────────┘

       Total = 11 bits
```

#### Extended CAN Identifier – 29 Bits

```text
          29-bit Identifier
     ┌───────────┬──────────────────┐
     │ Base ID   │ Extended ID      │
     │ 11 bits   │ 18 bits          │
     └───────────┴──────────────────┘

       11 bits + 18 bits = 29 bits
```

**Comparison:**

| Feature | Standard CAN | Extended CAN |
|---|---:|---:|
| Identifier length | 11 bits | 29 bits |
| Number of possible identifiers | 2¹¹ = 2,048 | 2²⁹ = 536,870,912 |
| IDE bit | 0 | 1 |

The IDE (Identifier Extension) bit indicates whether the frame uses the Standard or Extended identifier format.
```

### IDE Bit

IDE stands for Identifier Extension.

It indicates which identifier format is being used.

- IDE = 0: Standard CAN frame.
- IDE = 1: Extended CAN frame.

## 2.4 CAN Message Format: ACK Bit

ACK stands for Acknowledgement.

The ACK field is used to indicate that at least one receiving node has received the frame without detecting an error.

It is located after the CRC field.

The ACK field contains two parts:

1. ACK Slot
2. ACK Delimiter

### 1. ACK Slot

The ACK slot is one bit long.

During transmission, the transmitting node sends a recessive bit in the ACK slot.

A receiving node that has received the frame correctly can overwrite this recessive bit with a dominant bit.

Therefore:

- Dominant bit in ACK slot: At least one receiver acknowledged the frame.
- Recessive bit in ACK slot: No receiver acknowledged the frame.

### 2. ACK Delimiter

The ACK delimiter is one recessive bit long.

It separates the ACK slot from the remaining part of the frame.

### CAN Acknowledgement (ACK) Field

```text
             ACK FIELD
        ┌───────────┬───────────────┐
        │ ACK Slot  │ ACK Delimiter │
        │  1 bit    │    1 bit      │
        └───────────┴───────────────┘
```

#### ACK Slot – How acknowledgement happens

```text
Transmitter:
              Recessive (1)
                   │
                   ▼
             ┌───────────┐
             │ ACK Slot  │
             └───────────┘
                   ▲
                   │
Receiver:
       Sends Dominant (0) if it
       correctly receives the frame.

Result on the bus:
       Dominant (0) is observed.
```

**Important points:**

1. The transmitter sends a recessive bit during the ACK Slot.
2. A receiver that correctly receives the frame drives the bus dominant during this slot.
3. The ACK Delimiter is recessive.
4. If no receiver acknowledges the frame, the transmitter detects an ACK error.

An ACK confirms that at least one node received the frame correctly at the CAN protocol level. It does not guarantee that the receiving application has processed the message.
```
## 2.5 CAN Message Format: EOF, IFS and SOF

1. SOF - Start of Frame
2. EOF - End of Frame
3. IFS - Interframe Space

These fields help identify frame boundaries and organize communication on the bus.

### 1. SOF (Start of Frame)

SOF stands for Start of Frame.

It indicates the beginning of a CAN frame.

In Classical CAN, SOF consists of one dominant bit (logic 0).

When the bus is idle, it remains in the recessive state. A node starts a new frame by transmitting a dominant SOF bit.

This transition indicates that a new message is beginning.

### 2. EOF (End of Frame)

EOF stands for End of Frame.

It indicates that the transmission of the CAN frame has been completed.

In Classical CAN, EOF consists of seven consecutive recessive bits.

After EOF, the frame is considered complete.

### 3. IFS (Interframe Space)

IFS stands for Interframe Space.

It separates one CAN frame from the next and provides a period during which the bus is not used for transmitting another frame.

The basic intermission field consists of three recessive bits.

The interframe space also includes additional bus management rules for certain node states.

### Diagram: SOF, EOF and IFS

       START OF FRAME                     END OF FRAME

       +-----+-----------------------+------------------+
       | SOF |       CAN Frame       |       EOF        |
       |  1  |                       |   7 recessive    |
       | bit |                       |       bits       |
       +-----+-----------------------+------------------+
                                             |
                                             v
                                      +-------------+
                                      |    IFS      |
                                      | Intermission|
                                      |  3 bits     |
                                      +-------------+


## 2.6 CAN Remote Frame

A Remote Frame is a type of CAN frame used by a node to request information from another node.

Unlike a Data Frame, a Remote Frame does not contain an actual data payload.

Instead, it requests another node to transmit a Data Frame with the corresponding identifier.

### Purpose of a Remote Frame

Suppose one node needs a particular type of information from another node.

Instead of sending the actual data, it can transmit a Remote Frame requesting that information.

The receiving node can then respond with a Data Frame containing the requested information.

### Structure of a Remote Frame

A Classical CAN Remote Frame contains:
```text
        CAN REMOTE FRAME
        ─────────────────────────────────────────────────────►

+-----+-------------+---------+-----+-----+-----+
| SOF | Arbitration | Control | CRC | ACK | EOF |
+-----+-------------+---------+-----+-----+-----+
                    |
                    | No Data Field
                    |
                    X
```

- RTR bit = 1 (Recessive).
- Does not contain a Data Field.
- Requests a Data Frame with the same identifier.
#### 1. CAN Data Frame

A Data Frame is used when a node wants to transmit actual information to other nodes.

```text
        CAN DATA FRAME
        ─────────────────────────────────────────────────────►

+-----+-------------+---------+------------+-----+-----+-----+
| SOF | Arbitration | Control | Data Field | CRC | ACK | EOF |
+-----+-------------+---------+------------+-----+-----+-----+
                              |            |
                              | 0 to 8     |
                              | data bytes |
                              +------------+
```

- RTR bit = 0 (Dominant)
- Contains actual data.
- Used to send sensor values, status information, and other messages.
- Start of Frame (SOF)
- Arbitration Field
- Control Field
- CRC Field
- ACK Field
- End of Frame (EOF)

It does not contain a Data Field.

### RTR Bit

RTR stands for Remote Transmission Request.

It distinguishes a Data Frame from a Remote Frame.

For Classical CAN:

- RTR = 0 (Dominant): Data Frame.
- RTR = 1 (Recessive): Remote Frame.

### Data Frame vs Remote Frame

| Feature | Data Frame | Remote Frame |
|---|---|---|
| Purpose | Sends information | Requests information |
| RTR bit | 0 (Dominant) | 1 (Recessive) |
| Data Field | Present | Not present |
| Data bytes | 0–8 bytes | No data bytes |
| Use | Transmitting sensor data | Requesting a particular message |


### Remote Frame Communication Example

Consider two nodes:

- Node A needs temperature information.
- Node B provides temperature information.


1. Node A sends a Remote Frame containing the identifier associated with the temperature message.
2. Node B recognizes the identifier.
3. Node B prepares a Data Frame with the same identifier.
4. Node B transmits the actual temperature information.
5. Node A receives the Data Frame.

### Diagram: Remote Frame Communication

       +----------------+
       |     Node A     |
       | Data Request   |
       +--------+-------+
                |
                | Remote Frame
                | (RTR = 1)
                v
       +----------------+
       |     Node B     |
       | Data Provider  |
       +--------+-------+
                |
                | Data Frame
                | (RTR = 0)
                v
       +----------------+
       |     Node A     |
       | Receives Data  |
       +----------------+


# 3. CAN BUS ARBITRATION

## 3.1 Understanding CAN Bit-Wise Arbitration

CAN is a multi-master communication protocol. This means that any node connected to the CAN network can attempt to transmit a message whenever the bus is available.

But what happens when two or more nodes try to transmit at exactly the same time?

If all nodes transmit their messages without any coordination, their data could overlap and become corrupted.

To avoid this situation, CAN uses a mechanism called **Bus Arbitration**.

Arbitration is the process used by CAN to decide which node gets permission to continue transmitting when multiple nodes attempt to access the bus simultaneously.

CAN uses a method called **bit-wise arbitration**. During this process, nodes transmit their message identifiers bit by bit while continuously monitoring the actual state of the bus.

The message with the higher priority wins arbitration and continues transmitting. The other nodes stop transmitting and wait for the bus to become available again.

An important advantage of CAN arbitration is that the winning message is not corrupted during this process.

## 3.2 Why is Arbitration Required?

Consider three microcontrollers connected to the same CAN bus.

- Node A wants to transmit a message.
- Node B wants to transmit another message.
- Node C also wants to transmit information.

Suppose all three nodes detect that the bus is idle and begin transmission at the same time.

Since they share the same communication bus, only one message can win arbitration and continue transmitting.

CAN therefore needs a method to determine which message has priority.

Arbitration provides this mechanism.


                 +----------+
                 |  Node A  |
                 +----+-----+
                      |
                 +----+-----+
                 |  Node B  |
                 +----+-----+
                      |
                 +----+-----+
                 |  Node C  |
                 +----+-----+
                      |
              ===================
                  CAN Bus

All three nodes are connected to the same bus and may attempt transmission when the bus is available.

## 3.3 Dominant and Recessive Bits During Arbitration

To understand arbitration, it is necessary to remember the two logical states used in CAN communication.

- Dominant bit = Logic 0
- Recessive bit = Logic 1

The dominant state always overrides the recessive state.

This means that if one node transmits a dominant bit and another node transmits a recessive bit at the same time, the actual bus state becomes dominant.

### Dominant and Recessive Behaviour

| Node A | Node B | Actual Bus State |
|---|---|---|
| 0 (Dominant) | 0 (Dominant) | 0 (Dominant) |
| 0 (Dominant) | 1 (Recessive) | 0 (Dominant) |
| 1 (Recessive) | 0 (Dominant) | 0 (Dominant) |
| 1 (Recessive) | 1 (Recessive) | 1 (Recessive) |

This behaviour is the foundation of CAN arbitration.

### How Does a Node Detect That It Has Lost Arbitration?

During transmission, each CAN node also monitors the actual bus state.

The node compares the bit it is transmitting with the bit it reads from the bus.

- If both bits match, the node continues transmitting.
- If the node transmits a recessive bit but reads a dominant bit, it detects that another node has higher priority.

The node then stops transmitting and becomes a receiver.

This is known as losing arbitration.


## 3.4 Bit-Wise Arbitration Example

Consider:

- Node A has the identifier 0x100.
- Node B has the identifier 0x120.

Both identifiers are 11-bit Standard CAN identifiers.

Convert the identifiers into binary:

Node A:

0x100 = 256 

Binary = 00100000000

Node B:

0x120 = 288 

Binary = 00100100000

Since CAN transmits the most significant identifier bit first, arbitration begins by comparing the identifier bits from left to right.

### Identifier Comparison

| Bit Position | Node A (0x100) | Node B (0x120) | Bus State |
|---|---|---|---|
| 1 | 0 | 0 | 0 |
| 2 | 0 | 0 | 0 |
| 3 | 1 | 1 | 1 |
| 4 | 0 | 0 | 0 |
| 5 | 0 | 0 | 0 |
| 6 | 0 | 1 | 0 |
| 7 | 0 | - | 0 |
| 8 | 0 | - | 0 |
| 9 | 0 | - | 0 |
| 10 | 0 | - | 0 |
| 11 | 0 | - | 0 |

At bit position 6:

- Node A transmits 0 (dominant).
- Node B transmits 1 (recessive).
- The actual bus state becomes 0 (dominant).

Node B reads the bus and realizes that it transmitted a recessive bit but the bus is dominant.

Therefore, Node B loses arbitration and stops transmitting.

Node A continues transmitting its remaining message.

### Arbitration Result

+----------------------+----------------------+
|        Node A        |        Node B        |
+----------------------+----------------------+
| Identifier: 0x100    | Identifier: 0x120   |
| Binary: 00100000000  | Binary: 00100100000 |
+----------------------+----------------------+
             |                   |
             +---------+---------+
                       |
                Bit-wise comparison
                       |
                 Bit position 6
                       |
              Node A sends 0
              Node B sends 1
                       |
              Actual bus state = 0
                       |
              +--------+--------+
              |                 |
        Node A wins       Node B loses
        continues         stops transmitting
        transmission      and waits

### Final Result

Node A wins arbitration because its identifier has a lower numerical value than Node B's identifier.

In this example, the first differing identifier bit is:

- Node A: Dominant (0)
- Node B: Recessive (1)

Since dominant overrides recessive, Node A continues transmitting.

Node B does not generate an error. It waits and retries when the bus becomes available.

## 3.5 Important Rules of CAN Arbitration

1. Arbitration begins when multiple nodes attempt to transmit while the bus is available.

2. Nodes compare their transmitted bits with the actual bus state.

3. CAN transmits the most significant identifier bit first.

4. A dominant bit (0) overrides a recessive bit (1).

5. A node transmitting recessive but reading dominant loses arbitration.

6. The node that wins arbitration continues transmitting without restarting its frame.

7. Nodes that lose arbitration stop transmitting and wait for another opportunity.

8. Losing arbitration is not considered a communication error.

9. For identifiers of the same frame format, the lower numerical identifier generally has higher priority.


# 4. STM32 bxCAN

## 4.1 STM32 bxCAN Introduction

After understanding the basic CAN protocol, the next step is to learn how CAN communication is implemented using a microcontroller.

STM32 microcontrollers provide an internal CAN peripheral that handles the CAN communication protocol. In STM32F4 devices such as the STM32F407, this peripheral is called **bxCAN**.

bxCAN stands for Basic Extended CAN. It supports Classical CAN communication and provides the hardware required to transmit and receive CAN messages.

The bxCAN peripheral handles several communication-related operations, including:

- CAN message transmission.
- CAN message reception.
- Message arbitration.
- Error detection and handling.
- Message filtering.
- Interrupt generation.
- Communication timing configuration.

The STM32 microcontroller communicates with the bxCAN peripheral through its internal registers and HAL driver functions.

However, the bxCAN peripheral cannot directly generate the electrical signals required by the physical CAN bus. An external CAN transceiver is normally required to connect the microcontroller to the CAN_H and CAN_L lines.

The STM32F407 contains two CAN controllers:

- CAN1
- CAN2

These are Classical CAN controllers based on the bxCAN architecture.

## 4.2 STM32 bxCAN Block Diagram

To understand how the bxCAN peripheral works, it is useful to look at its internal communication path.

The application program runs on the STM32 processor. It prepares the CAN message and passes it to the bxCAN peripheral for transmission.

During reception, the bxCAN peripheral receives messages from the CAN bus, checks them, and makes accepted messages available to the processor.

### Simplified STM32 bxCAN Block Diagram

                 +----------------------------+
                 |       STM32 Processor      |
                 |                            |
                 |      Application Code      |
                 +-------------+--------------+
                               |
                               |
                 +-------------v--------------+
                 |       STM32 bxCAN          |
                 |                            |
                 |  +----------------------+  |
                 |  | Transmit Mailboxes    |  |
                 |  +----------------------+  |
                 |             |              |
                 |  +----------------------+  |
                 |  | CAN Protocol Engine   |  |
                 |  | Arbitration           |  |
                 |  | Frame Generation      |  |
                 |  | Error Handling        |  |
                 |  +----------------------+  |
                 |             |              |
                 |  +----------------------+  |
                 |  | Acceptance Filters   |  |
                 |  +----------------------+  |
                 |             |              |
                 |  +----------------------+  |
                 |  | Receive FIFOs        |  |
                 |  +----------------------+  |
                 +-------------+--------------+
                               |
                        CAN TX / CAN RX
                               |
                 +-------------v--------------+
                 |       CAN Transceiver      |
                 +-------------+--------------+
                               |
                         CAN_H / CAN_L
                               |
                         CAN Bus Network

### Important bxCAN Blocks

#### 1. Transmit Mailboxes

Transmit mailboxes temporarily store CAN messages waiting to be transmitted.

The STM32F407 bxCAN peripheral provides three transmit mailboxes.

The application program loads the message information into an available mailbox and requests transmission.

The CAN hardware then manages the transmission process.

#### 2. CAN Protocol Engine

The CAN protocol engine handles the communication rules required by the CAN standard.

Its responsibilities include:

- Frame generation.
- Arbitration.
- Bit monitoring.
- Error detection.
- Acknowledgement handling.
- Automatic retransmission under applicable conditions.

#### 3. Acceptance Filters

Acceptance filters determine which received CAN messages should be accepted by the controller.

Instead of passing every received message to the application, the filters allow the controller to select messages based on configured identifiers and masks.

#### 4. Receive FIFOs

FIFO stands for First In, First Out.

Received messages that pass the acceptance filters are stored in receive FIFOs.

The STM32F407 bxCAN peripheral provides two receive FIFOs:

- FIFO 0
- FIFO 1

The application can read the received messages from the appropriate FIFO.

#### 5. CAN Transceiver Interface

The bxCAN peripheral communicates with an external CAN transceiver through its CAN_TX and CAN_RX signals.

The transceiver connects these signals to the differential CAN bus.

## 4.3 STM32 bxCAN Self-Test Modes

While developing a CAN application, it is useful to test the transmission and reception functions without immediately connecting the microcontroller to an external CAN network.

The STM32 bxCAN peripheral provides different operating modes, including normal mode, loopback mode, silent mode, and silent loopback mode.

### 1. Normal Mode

Normal mode is used for actual CAN communication through an external CAN transceiver and a physical CAN bus.

In this mode:

- The controller communicates with the external bus.
- Messages are transmitted through the transceiver.
- Other nodes can receive the messages.
- Normal arbitration and acknowledgement mechanisms apply.

### 2. Loopback Mode

Loopback mode is mainly used for internal testing.

In this mode, the CAN controller internally routes its transmitted messages back to its own receive path.

This allows the application to test transmission and reception without requiring an external CAN bus connection.

Important characteristics:

- No external CAN bus is required for the internal loopback test.
- The controller can receive its own transmitted message.
- The transceiver is not needed for the internal test.
- It is useful for checking the software configuration and message handling.

### 3. Silent Mode

Silent mode allows the CAN controller to monitor bus communication without actively transmitting messages onto the bus.

It is useful when observing network traffic without disturbing normal communication.

### 4. Silent Loopback Mode

Silent loopback mode combines internal loopback testing with silent bus monitoring.

It allows the controller to test its own transmission and reception internally while monitoring the physical bus without actively driving it.

### Comparison of bxCAN Modes

| Mode | Transmits on Physical Bus | Internal Loopback | Main Purpose |
|---|---|---|---|
| Normal | Yes | No | Actual CAN communication |
| Loopback | No | Yes | Internal self-testing |
| Silent | No active transmission | No | Monitoring CAN traffic |
| Silent Loopback | No active transmission | Yes | Internal testing and bus monitoring |

## 4.4 CAN Loopback Mode: Project Creation

Before writing CAN communication code, a project must be created and the required microcontroller peripherals must be configured.

STM32CubeIDE provides a graphical configuration tool called STM32CubeMX.

It allows the user to configure:

- Microcontroller pins.
- Clock settings.
- Peripheral selection.
- CAN operating parameters.
- NVIC interrupts.
- HAL driver initialization.

### Steps to Create the Project

1. Open STM32CubeIDE.
2. Create a new STM32 project.
3. Select the required microcontroller or development board.
4. Choose the STM32F407VGT6 microcontroller if using the corresponding device.
5. Open the device configuration (.ioc) file.
6. Locate the Connectivity section.
7. Enable CAN1.
8. Configure the required CAN parameters.
9. Select the appropriate operating mode for the loopback test.
10. Generate the initialization code.

### Why is CAN1 Selected?

The STM32F407 contains two bxCAN peripherals, CAN1 and CAN2.

CAN1 is commonly used for basic CAN communication experiments.

For an initial loopback experiment, CAN1 can be configured without connecting an external CAN transceiver.

## 4.5 CAN Bit Timing Calculation

Bit timing is one of the most important configurations in CAN communication.

All nodes connected to a CAN network must use compatible communication bit timing so that they can correctly interpret the transmitted bits.

The CAN bit time is divided into several segments.

### CAN Bit Time Structure

A single CAN bit time consists of:

1. Synchronization Segment (SYNC_SEG)
2. Propagation Segment (PROP_SEG)
3. Phase Segment 1 (PHASE_SEG1)
4. Phase Segment 2 (PHASE_SEG2)

### Diagram: CAN Bit Time

| SYNC_SEG | PROP_SEG | PHASE_SEG1 | PHASE_SEG2 |
|---|---|---|---|
| 1 TQ | Configurable | Configurable | Configurable |

TQ stands for Time Quantum.

One Time Quantum is the basic unit used to calculate CAN bit timing.

The total number of time quanta in one bit is:

Total TQ = 1 + BS1 + BS2

Where:

- BS1 = Propagation Segment + Phase Segment 1
- BS2 = Phase Segment 2

### Bitrate Formula

For STM32 bxCAN:

CAN Bitrate = CAN Clock / (Prescaler × Total TQ)

Therefore:

CAN Bitrate = CAN Clock / [Prescaler × (1 + BS1 + BS2)]

### Sample Point

The sample point is the position within a CAN bit where the receiver samples the bus state.

It is calculated as:

Sample Point = [(1 + BS1) / (1 + BS1 + BS2)] × 100%

## 4.6 CAN Loopback Mode: Initialization Function

After configuring the CAN peripheral in STM32CubeIDE, initialization code is generated.

In STM32 HAL, CAN initialization is generally performed using a CAN handle.

For example:

    CAN_HandleTypeDef hcan1;

The handle stores the configuration and runtime information associated with the CAN1 peripheral.

### Example Initialization Code

    hcan1.Instance = CAN1;

    hcan1.Init.Prescaler = 6;
    hcan1.Init.Mode = CAN_MODE_LOOPBACK;

    hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
    hcan1.Init.TimeSeg1 = CAN_BS1_11TQ;
    hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;

    hcan1.Init.TimeTriggeredMode = DISABLE;
    hcan1.Init.AutoBusOff = DISABLE;
    hcan1.Init.AutoWakeUp = DISABLE;
    hcan1.Init.AutoRetransmission = ENABLE;
    hcan1.Init.ReceiveFifoLocked = DISABLE;
    hcan1.Init.TransmitFifoPriority = DISABLE;

    if (HAL_CAN_Init(&hcan1) != HAL_OK)
    {
        Error_Handler();
    }

### Explanation of Important Parameters

- Instance: Selects the CAN peripheral.
- Prescaler: Divides the CAN clock to generate the required timing.
- Mode: Selects the operating mode.
- SyncJumpWidth: Sets the synchronization jump width.
- TimeSeg1: Configures the propagation and first phase segment.
- TimeSeg2: Configures the second phase segment.
- AutoRetransmission: Controls automatic retransmission behaviour.
- ReceiveFifoLocked: Controls FIFO behaviour when it becomes full.
- TransmitFifoPriority: Selects the transmit mailbox priority method.

After initialization, the CAN peripheral must be started using:

    HAL_CAN_Start(&hcan1);

The application should check the returned status to confirm that the operation was successful.

## 4.7 Exploring bxCAN Transmit Path

The transmit path describes how a message moves from the application program to the CAN bus.

The application first prepares the message information. This information is then loaded into a transmit mailbox.

The bxCAN hardware handles the remaining protocol operations and attempts to transmit the message.

### Transmit Path

    Application Program
            |
            v
    Prepare CAN Header
            |
            v
    Prepare Data Bytes
            |
            v
    Load Transmit Mailbox
            |
            v
    CAN Protocol Engine
            |
            v
    Arbitration and Transmission
            |
            v
    CAN Transceiver
            |
            v
    Physical CAN Bus

### Important Transmit Functions

STM32 HAL provides functions to manage CAN transmission.

Common functions include:

- HAL_CAN_AddTxMessage()
- HAL_CAN_GetTxMailboxesFreeLevel()
- HAL_CAN_IsTxMessagePending()
- HAL_CAN_GetTxMailboxesFreeLevel()

The application uses these functions to check mailbox availability, load messages, and monitor transmission status.

## 4.8 CAN Loopback Mode: Transmit Function

Before transmitting a CAN message, the application must prepare a message header and a data buffer.

The message header contains information such as:

- Standard or extended identifier.
- Identifier value.
- Data frame or remote frame selection.
- Data length.
- Other frame control options.

### Example CAN Message Header

    CAN_TxHeaderTypeDef TxHeader;

    uint8_t TxData[8];

### Example Configuration

    TxHeader.StdId = 0x123;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 8;

The data buffer can be filled with values:

    TxData[0] = 10;
    TxData[1] = 20;
    TxData[2] = 30;
    TxData[3] = 40;
    TxData[4] = 50;
    TxData[5] = 60;
    TxData[6] = 70;
    TxData[7] = 80;

The message is then passed to the CAN transmit function.

    uint32_t TxMailbox;

    if (HAL_CAN_AddTxMessage(&hcan1,
                             &TxHeader,
                             TxData,
                             &TxMailbox) != HAL_OK)
    {
        Error_Handler();
    }

### Explanation

- StdId: Sets the 11-bit Standard CAN identifier.
- IDE: Selects the identifier format.
- RTR: Selects Data Frame or Remote Frame.
- DLC: Specifies the number of data bytes.
- TxData: Stores the message payload.
- TxMailbox: Identifies the mailbox selected for transmission.

The HAL function loads the message into an available transmit mailbox.

In loopback mode, the transmitted message is internally routed to the receive path.

## 4.9 Understanding bxCAN Operating Modes

The STM32 bxCAN peripheral supports different operating modes for different application requirements.

The main operating modes are:

### Normal Mode

Used for communication with other CAN nodes through a physical CAN bus.

### Loopback Mode

Used to test the CAN controller internally by routing transmitted messages back to the receive path.

### Silent Mode

Used to monitor bus communication without actively transmitting onto the bus.

### Silent Loopback Mode

Used for internal loopback testing while also monitoring the external bus.

### Why Use Loopback Mode First?

When developing a CAN application, there may initially be no second CAN node or external transceiver available.

Loopback mode allows the developer to test basic transmission and reception software before connecting the physical CAN network.

It helps verify:

- CAN initialization.
- Message header configuration.
- Data transmission.
- Receive FIFO operation.
- Message reception and decoding.

However, loopback mode does not verify the external wiring, transceiver, termination, or communication with another physical node.

## 4.10 CAN Loopback Mode: Receive Implementation

After a CAN message is transmitted in loopback mode, the controller internally routes it to the receive path.

The received message is stored in one of the receive FIFOs.

The application can check whether a message is available and then retrieve it.

### Receive Path

    CAN Controller
          |
          v
    Receive Message
          |
          v
    Acceptance Filters
          |
          v
    Receive FIFO
          |
          v
    Application Reads Message
          |
          v
    Process Received Data

### Important Receive Functions

STM32 HAL provides several functions for receiving CAN messages.

Common functions include:

- HAL_CAN_GetRxFifoFillLevel()
- HAL_CAN_GetRxMessage()

### Example Receive Variables

    CAN_RxHeaderTypeDef RxHeader;

    uint8_t RxData[8];

### Checking Received Messages

    if (HAL_CAN_GetRxFifoFillLevel(&hcan1,
                                   CAN_RX_FIFO0) > 0)
    {
        if (HAL_CAN_GetRxMessage(&hcan1,
                                 CAN_RX_FIFO0,
                                 &RxHeader,
                                 RxData) == HAL_OK)
        {
            // Process received message
        }
    }

### Explanation

- HAL_CAN_GetRxFifoFillLevel(): Checks how many messages are waiting in the selected FIFO.
- HAL_CAN_GetRxMessage(): Retrieves a received message.
- RxHeader: Stores the received frame information.
- RxData: Stores the received data bytes.

The application can then inspect the identifier, DLC, and payload.

## 4.11 CAN Loopback Connection Details

One advantage of internal loopback mode is that it does not require an external CAN bus connection for basic controller testing.

The controller internally routes transmitted data back to its own receive path.

### Internal Loopback Concept

       +--------------------------------+
       |         STM32F407              |
       |                                |
       |       +----------------+       |
       |       |   bxCAN        |       |
       |       |                |       |
       |       |  TX Path       |       |
       |       |      |         |       |
       |       |      v         |       |
       |       |  Loopback      |       |
       |       |      |         |       |
       |       |      v         |       |
       |       |  RX Path       |       |
       |       +----------------+       |
       |                                |
       +--------------------------------+

For an internal loopback test:

- No external CAN transceiver is required.
- No CAN_H or CAN_L wiring is required.
- No second CAN node is required.
- No external termination resistors are required.

The test is useful for checking the internal CAN controller and software configuration.

### External CAN Connection

For actual communication with another CAN node, the hardware arrangement is different.

    STM32F407 Board                 CAN Transceiver
    +-------------+                +---------------+
    |             |                |               |
    | CAN_TX -----+--------------->| TXD           |
    |             |                |               |
    | CAN_RX <----+----------------| RXD           |
    |             |                |               |
    +-------------+                | CAN_H --------+------ CAN_H
                                   | CAN_L --------+------ CAN_L
                                   +---------------+

A physical CAN network also requires suitable bus wiring and termination.

## 4.12 Testing and Protocol Decoding

After configuring transmission and reception, the next step is to verify that the transmitted message is received correctly.

A basic loopback test can be performed by transmitting a known identifier and data pattern and checking the received message.

### Example Test

Transmitted message:

- Identifier: 0x123
- DLC: 8
- Data: 10, 20, 30, 40, 50, 60, 70, 80

Expected received message:

- Identifier: 0x123
- DLC: 8
- Data: 10, 20, 30, 40, 50, 60, 70, 80

### Verification Steps

1. Initialize the CAN peripheral.
2. Configure the controller in loopback mode.
3. Start the CAN peripheral.
4. Prepare the transmit header.
5. Fill the transmit data buffer.
6. Send the message.
7. Check the receive FIFO.
8. Read the received message.
9. Compare the received identifier and data with the transmitted values.

If the transmitted and received values match, the basic internal loopback communication test is successful.

### What is Protocol Decoding?

Protocol decoding means examining the transmitted communication signal and interpreting its individual fields.

A CAN decoder can display information such as:

- Start of Frame.
- Identifier.
- Frame type.
- Data Length Code.
- Data bytes.
- CRC.
- Acknowledgement.
- End of Frame.

A CAN protocol analyzer or a suitable logic analyzer can be used for this purpose when observing actual physical CAN traffic.

An internal loopback test alone does not produce an external CAN bus waveform.

## 4.13 STM32 bxCAN RX Block Diagram and Acceptance Filters

The receive path is responsible for accepting incoming CAN messages and making them available to the application.

When a frame reaches the bxCAN controller, the hardware checks the message using its configured acceptance filters.

Messages that satisfy the filter configuration are stored in the assigned receive FIFO.

### Receive Block Diagram

             CAN Bus
                |
                v
          CAN Transceiver
                |
                v
          bxCAN Controller
                |
                v
         Acceptance Filters
                |
          +-----+-----+
          |           |
          v           v
       FIFO 0       FIFO 1
          |           |
          +-----+-----+
                |
                v
         Application Code
                |
                v
         Process CAN Data

### What are Acceptance Filters?

Acceptance filters are hardware mechanisms used to decide which CAN messages should be accepted by the receive section of the controller.

For example, suppose a CAN network contains messages with identifiers:

- 0x100
- 0x200
- 0x300
- 0x400

If an application only needs messages with identifier 0x200, the acceptance filter can be configured to accept the required message and reject other nonmatching messages.

This reduces unnecessary message processing by the application.

### Why are Filters Important?

- They help select relevant CAN messages.
- They reduce unnecessary processing.
- They allow messages to be assigned to different receive FIFOs.
- They provide hardware-level message selection.


# Chapter 5: STM32 bxCAN Frame Filtering

## 5.1 Introduction to CAN Frame Filtering

In a CAN network, multiple nodes communicate using the same CAN bus. Every node can observe the messages transmitted on the bus.

However, a particular node may not need every message transmitted by other nodes.

For example:

- Node A transmits steering angle information.
- Node B transmits motor speed information.
- Node C transmits temperature information.

If a receiving node is interested only in steering angle information, processing every incoming message would waste CPU time and memory.

To avoid this, the STM32 bxCAN peripheral provides a feature called **Acceptance Filtering**.

Acceptance filtering allows the CAN controller to decide which received messages should be accepted and stored in its receive FIFO.

### Why is filtering required?

1. Reduces unnecessary message processing.
2. Allows the controller to receive only selected CAN identifiers.
3. Reduces CPU workload.
4. Helps organize communication between multiple CAN nodes.
5. Makes message handling more efficient.

## 5.2 What is CAN Acceptance Filtering?

Acceptance filtering is a hardware mechanism inside the CAN controller.

When a CAN frame arrives, the controller checks its identifier against the configured filter settings.

Depending on the result:

- If the frame matches the filter, it is accepted and placed into the assigned receive FIFO.
- If the frame does not match, it is rejected by the acceptance filter.

### Acceptance Filtering Diagram

```text
                 CAN BUS
                    |
                    v
             Incoming CAN Frame
                    |
                    v
             +--------------+
             | CAN Receiver |
             +--------------+
                    |
                    v
          +---------------------+
          | Acceptance Filtering|
          +---------------------+
                    |
             Compare CAN ID
                    |
             +------+------+
             |             |
             v             v
         ID Matches     ID Does Not
          Filter          Match
             |             |
             v             v
          ACCEPT         REJECT
             |
             v
       +-------------+
       | Receive FIFO|
       +-------------+
             |
             v
       STM32 Application
```

## 5.3 Acceptance Filter Banks

The STM32 bxCAN peripheral uses configurable filter banks to identify which CAN messages should be accepted.

A filter bank contains registers that store the identifier and mask or identifier-list information.

These filter banks can be configured using STM32 HAL functions.

Each filter configuration specifies:

- Filter bank number.
- Filter mode.
- Filter scale.
- Identifier value.
- Identifier mask (when using mask mode).
- Receive FIFO assignment.
- Filter activation status.

### Filter Bank Concept

```text
              STM32 bxCAN
          +-------------------+
          |   Filter Banks    |
          +-------------------+
          |                   |
          |   Filter Bank 0   |
          |   Filter Bank 1   |
          |   Filter Bank 2   |
          |        ...        |
          |   Filter Bank N   |
          |                   |
          +-------------------+
                    |
                    v
             Accepted Frames
                    |
             +------+------+
             |             |
             v             v
           FIFO 0        FIFO 1
```

The STM32F407 has CAN1 and CAN2 peripherals. Their filter banks are shared, with a configurable division between CAN1 and CAN2.

The `SlaveStartFilterBank` setting determines where the CAN2 filter-bank allocation begins.

## 5.4 Types of Filter Modes

The bxCAN peripheral supports two main filter modes:

1. Identifier Mask Mode.
2. Identifier List Mode.

### A. Identifier Mask Mode

In mask mode, the controller compares selected identifier bits with the configured filter identifier.

The mask determines which bits must match.

- Mask bit = 1: The corresponding identifier bit must match.
- Mask bit = 0: The corresponding identifier bit is ignored.

#### Example

Suppose we want to accept only Standard CAN identifier `0x123`.

```text
Received Identifier:  0x123
Configured Identifier:0x123
Mask:                 0x7FF
                      |
                      v
              All 11 ID bits
                are checked
                      |
                      v
                   ACCEPT
```

If another identifier, such as `0x124`, arrives, it will not match the configured identifier and will be rejected.

Mask mode is useful when we want to accept a particular identifier or a group of identifiers sharing selected bits.

### B. Identifier List Mode

In list mode, the filter is configured with specific identifiers.

The received identifier is checked against the identifiers stored in the filter.

#### Identifier List Diagram

```text
           Incoming CAN Identifier
                     |
                     v
              +-------------+
              | Filter List |
              +-------------+
              |    0x100    |
              |    0x120    |
              |    0x150    |
              +-------------+
                     |
              Compare incoming ID
                     |
          +----------+----------+
          |                     |
          v                     v
      ID Matches             No Match
          |                     |
          v                     v
       ACCEPT                 REJECT
```

List mode is useful when a node needs to receive a specific collection of identifiers.

## 5.5 Filter Scale: 16-bit and 32-bit

The bxCAN peripheral supports two filter scales:

- 16-bit filter scale.
- 32-bit filter scale.

These settings determine how identifier and mask information is stored in the filter registers.

### 16-bit Filter Scale

The 16-bit scale allows filter information to be stored in 16-bit register sections.

It can represent multiple filter entries within a filter bank.

### 32-bit Filter Scale

The 32-bit scale uses a 32-bit filter entry.

It supports the full identifier comparison requirements for Standard and Extended CAN identifiers.

### Comparison

| Feature | 16-bit Scale | 32-bit Scale |
|---|---|---|
| Filter entry size | 16 bits | 32 bits |
| Register usage | Smaller entries | Larger entries |
| Identifier handling | Limited representation | Full identifier representation |
| Typical use | Multiple compact filter entries | Full Standard/Extended ID filtering |

The exact number of filter entries depends on the selected filter mode and scale.

## 5.6 Filter Mode vs Filter Scale

These two settings perform different functions.

| Setting | Purpose |
|---|---|
| Filter Mode | Determines whether identifiers are checked using mask mode or list mode. |
| Filter Scale | Determines whether the filter uses 16-bit or 32-bit entries. |


## 5.7 Receive FIFO Assignment

After a CAN frame passes the acceptance filter, it is placed into one of the receive FIFOs.

The bxCAN peripheral provides two receive FIFOs:

- FIFO 0
- FIFO 1

The filter configuration determines which FIFO receives the accepted message.

### Receive FIFO Diagram

```text
              CAN FRAME
                  |
                  v
          ACCEPTANCE FILTER
                  |
                  v
          Accepted CAN Frame
                  |
          +-------+-------+
          |               |
          v               v
        FIFO 0           FIFO 1
          |               |
          v               v
       CAN RX          CAN RX
       Handler         Handler
```

The application can read the received messages from the assigned FIFO using HAL functions.

## 5.8 Important HAL Data Structure: CAN_FilterTypeDef

STM32 HAL provides a structure named `CAN_FilterTypeDef`.

This structure contains the configuration parameters required to configure a bxCAN acceptance filter.

Example:

```c
CAN_FilterTypeDef filter = {0};
```

Important structure members:

| Member | Purpose |
|---|---|
| FilterBank | Selects the filter bank number. |
| FilterMode | Selects mask mode or list mode. |
| FilterScale | Selects 16-bit or 32-bit scale. |
| FilterIdHigh | Upper 16 bits of filter identifier information. |
| FilterIdLow | Lower 16 bits of filter identifier information. |
| FilterMaskIdHigh | Upper 16 bits of mask information. |
| FilterMaskIdLow | Lower 16 bits of mask information. |
| FilterFIFOAssignment | Selects FIFO 0 or FIFO 1. |
| FilterActivation | Enables or disables the filter. |
| SlaveStartFilterBank | Defines the CAN1/CAN2 filter-bank boundary. |

## 5.9 Configuring a CAN Filter Using HAL

Let's configure a filter to accept Standard CAN identifier `0x123`.

We will use:

- CAN1.
- 32-bit filter scale.
- Identifier Mask Mode.
- FIFO 0.
- Filter bank 0.

### Example Code

```c
CAN_FilterTypeDef filter = {0};

filter.FilterBank = 0;

filter.FilterMode = CAN_FILTERMODE_IDMASK;

filter.FilterScale = CAN_FILTERSCALE_32BIT;

/* Standard CAN ID = 0x123 */
filter.FilterIdHigh = (0x123 << 5);
filter.FilterIdLow = 0x0000;

/* Compare all 11 Standard ID bits */
filter.FilterMaskIdHigh = (0x7FF << 5);

/* Ignore the lower filter control bits */
filter.FilterMaskIdLow = 0x0000;

filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;

filter.FilterActivation = ENABLE;

/* Example split for a typical 28-bank configuration */
filter.SlaveStartFilterBank = 14;

if (HAL_CAN_ConfigFilter(&hcan1, &filter) != HAL_OK)
{
    Error_Handler();
}
```

### Understanding the Code

**1. Select filter bank**

```c
filter.FilterBank = 0;
```

Selects filter bank number 0.

**2. Select filter mode**

```c
filter.FilterMode = CAN_FILTERMODE_IDMASK;
```

Selects identifier mask mode.

**3. Select filter scale**

```c
filter.FilterScale = CAN_FILTERSCALE_32BIT;
```

Selects the 32-bit filter scale.

**4. Configure identifier**

```c
filter.FilterIdHigh = (0x123 << 5);
```

In the 32-bit bxCAN filter-register format, Standard CAN identifier bits occupy the upper portion of the filter entry. Therefore, the Standard ID is shifted left by five positions in `FilterIdHigh`.

**5. Configure identifier mask**

```c
filter.FilterMaskIdHigh = (0x7FF << 5);
```

The mask selects all 11 Standard CAN identifier bits for comparison.

**6. Select receive FIFO**

```c
filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
```

Accepted frames are assigned to FIFO 0.

**7. Enable the filter**

```c
filter.FilterActivation = ENABLE;
```

Enables the filter.

**8. Configure filter-bank split**

```c
filter.SlaveStartFilterBank = 14;
```

## 5.10 Starting CAN After Filter Configuration

The filter should be configured before starting the CAN peripheral.

A typical initialization sequence is:

```text
       Initialize CAN
             |
             v
      Configure CAN Filter
             |
             v
       Start CAN Peripheral
             |
             v
      Receive CAN Messages
             |
             v
       Read Receive FIFO
```

Example:

```c
HAL_CAN_ConfigFilter(&hcan1, &filter);

HAL_CAN_Start(&hcan1);
```

The return status of both HAL functions should be checked in an actual application.

## 5.11 Testing CAN Frame Filtering

We can test acceptance filtering using CAN loopback mode.

Suppose the filter is configured to accept only identifier `0x123`.

Transmit two messages:

| Message | CAN Identifier | Expected Result |
|---|---|---|
| Message 1 | 0x123 | Accepted |
| Message 2 | 0x124 | Rejected |

### Expected Behaviour

```text
              CAN TRANSMITTER
                     |
              +------+------+
              |             |
              v             v
           ID 0x123       ID 0x124
              |             |
              v             v
          CAN RECEIVER AND FILTER
                     |
                     v
             Compare CAN ID
                     |
              +------+------+
              |             |
              v             v
           ID 0x123       ID 0x124
              |             |
              v             v
           ACCEPT         REJECT
              |
              v
           FIFO 0
              |
              v
       Application Reads
        Received Message
```

### Testing Steps

1. Configure CAN in loopback mode.
2. Configure the acceptance filter for identifier `0x123`.
3. Start the CAN peripheral.
4. Transmit a message with identifier `0x123`.
5. Check whether the message is available in FIFO 0.
6. Transmit another message with identifier `0x124`.
7. Check whether it is rejected by the filter.

In loopback mode, ensure the selected filter accepts the transmitted identifier so that the frame can be received internally.

# Chapter 6: STM32 bxCAN Interrupts

## 6.1 Introduction to Interrupts

An interrupt is a mechanism that temporarily stops the normal execution of a program so that the processor can respond to an important event.

In embedded systems, several events may require immediate attention.

For example:

- A CAN message arrives.
- A timer reaches its configured value.
- A button is pressed.
- Data is received through UART.
- An ADC conversion is completed.

Instead of continuously checking whether an event has occurred, the processor can use interrupts.

When an interrupt occurs, the processor executes a special function called an Interrupt Service Routine (ISR).

After handling the interrupt, the processor returns to its previous execution.

## 6.2 Polling vs Interrupt Method

There are two common ways to check whether a CAN message has arrived.

### A. Polling Method

In polling, the processor continuously checks the CAN receive FIFO to determine whether a message is available.

Example:

```c
while (1)
{
    if (HAL_CAN_GetRxFifoFillLevel(
            &hcan1,
            CAN_RX_FIFO0) > 0)
    {
        HAL_CAN_GetRxMessage(
            &hcan1,
            CAN_RX_FIFO0,
            &RxHeader,
            RxData);
    }
}
```

The processor repeatedly checks the FIFO.

Even when no message is available, the program continues checking.

### B. Interrupt Method

In interrupt-based reception, the CAN peripheral generates an interrupt when a new message becomes available in the receive FIFO.

The processor responds to the event by executing an interrupt callback.

Example concept:

```text
          CAN MESSAGE ARRIVES
                   |
                   v
          Message enters FIFO
                   |
                   v
          Interrupt is generated
                   |
                   v
          Processor responds
                   |
                   v
          Callback function runs
                   |
                   v
          Message is retrieved
```

### Comparison

| Feature | Polling | Interrupt |
|---|---|---|
| Message checking | Repeatedly checks FIFO | Responds to an event |
| CPU usage | Can waste CPU time checking | CPU can perform other work |
| Response | Depends on polling frequency | Triggered by interrupt |
| Implementation | Generally simpler | Requires interrupt configuration |
| Suitable for | Simple applications | Event-driven applications |

## 6.3 How CAN Interrupts Work in STM32 bxCAN

The STM32 bxCAN peripheral supports different interrupt sources.

For receiving CAN messages, one commonly used interrupt is:

`CAN_IT_RX_FIFO0_MSG_PENDING`

This interrupt indicates that at least one received message is pending in FIFO 0.

### CAN Receive Interrupt Flow

```text
             CAN BUS
                |
                v
        Incoming CAN Frame
                |
                v
         CAN RX Peripheral
                |
                v
         Acceptance Filter
                |
                v
          Receive FIFO 0
                |
                v
       Message Pending Event
                |
                v
        CAN Interrupt Request
                |
                v
          NVIC Controller
                |
                v
       STM32 Interrupt Handler
                |
                v
       HAL CAN IRQ Handler
                |
                v
       HAL Callback Function
                |
                v
       Read Received CAN Data
```

## 6.4 What is NVIC?

NVIC stands for **Nested Vectored Interrupt Controller**.

It is part of the ARM Cortex-M processor architecture.

The NVIC manages interrupts generated by peripherals and other sources.

Its responsibilities include:

1. Enabling and disabling interrupts.
2. Managing interrupt priority.
3. Selecting which interrupt should be serviced.
4. Allowing higher-priority interrupts to interrupt lower-priority handlers.

In STM32, peripheral interrupts such as CAN, UART, timers, and ADC use the NVIC.

### NVIC Conceptual Diagram

```text
          STM32 PERIPHERALS
                 |
       +---------+---------+
       |         |         |
       v         v         v
      CAN       UART     TIMER
       |         |         |
       +---------+---------+
                 |
                 v
        +------------------+
        |       NVIC       |
        |                  |
        | Interrupt Enable |
        | Priority Control |
        +------------------+
                 |
                 v
             CPU CORE
                 |
                 v
        Execute Interrupt
              Handler
```

## 6.5 CAN Interrupt Configuration in STM32CubeIDE

To use CAN interrupts, we must configure the CAN peripheral and NVIC settings.

### Step 1: Open the .ioc File

1. Open your STM32CubeIDE project.
2. Open the project's `.ioc` file.
3. Select the CAN peripheral, such as CAN1.
4. Configure the required CAN parameters.
5. Open the NVIC Settings section.

### Step 2: Enable CAN Interrupt

In the NVIC Settings, enable the appropriate CAN interrupt.

For CAN1 on STM32F407, the relevant interrupt vectors include:

- CAN1 RX0 interrupt.
- CAN1 RX1 interrupt.
- CAN1 TX interrupt.
- CAN1 SCE interrupt.

For FIFO 0 message-pending notification, enable the CAN1 RX0 interrupt.

CubeIDE normally generates the required interrupt-handler function in:

`Core/Src/stm32f4xx_it.c`

## 6.6 HAL Function: HAL_CAN_ActivateNotification()

STM32 HAL provides a function to enable selected CAN interrupt notifications.

Syntax:

```c
HAL_StatusTypeDef HAL_CAN_ActivateNotification(
    CAN_HandleTypeDef *hcan,
    uint32_t ActiveITs
);
```

Example:

```c
HAL_CAN_ActivateNotification(
    &hcan1,
    CAN_IT_RX_FIFO0_MSG_PENDING
);
```

Explanation:

- `&hcan1`: Handle of the CAN peripheral.
- `CAN_IT_RX_FIFO0_MSG_PENDING`: Enables notification when a message is pending in FIFO 0.

This function enables the selected CAN notification inside the peripheral.

The corresponding NVIC interrupt must also be enabled.

## 6.7 HAL CAN Interrupt Handler

When the CAN peripheral generates an interrupt, the NVIC transfers execution to the corresponding interrupt handler.

For CAN1 FIFO 0, the handler is:

`CAN1_RX0_IRQHandler()`

CubeIDE generates this function in `stm32f4xx_it.c`.

Example:

```c
void CAN1_RX0_IRQHandler(void)
{
    HAL_CAN_IRQHandler(&hcan1);
}
```

### Understanding the Code

`CAN1_RX0_IRQHandler()` is the interrupt handler associated with the CAN1 FIFO 0 interrupt.

`HAL_CAN_IRQHandler()` is an STM32 HAL function that processes the CAN interrupt and identifies the event.

When the appropriate receive event is detected, HAL calls the corresponding callback function.

## 6.8 HAL Callback Function

A callback is a function that is automatically called by the HAL library when a particular event occurs.

For FIFO 0 message-pending events, STM32 HAL provides:

`HAL_CAN_RxFifo0MsgPendingCallback()`

Example:

```c
void HAL_CAN_RxFifo0MsgPendingCallback(
    CAN_HandleTypeDef *hcan)
{
    if (hcan->Instance == CAN1)
    {
        HAL_CAN_GetRxMessage(
            hcan,
            CAN_RX_FIFO0,
            &RxHeader,
            RxData
        );
    }
}
```

### Understanding the Code

**1. Callback function**

```c
void HAL_CAN_RxFifo0MsgPendingCallback(
    CAN_HandleTypeDef *hcan)
```

This function is called by HAL when a FIFO 0 message-pending notification occurs.

**2. Check CAN peripheral**

```c
if (hcan->Instance == CAN1)
```

This checks whether the interrupt belongs to CAN1.

**3. Read received message**

```c
HAL_CAN_GetRxMessage(
    hcan,
    CAN_RX_FIFO0,
    &RxHeader,
    RxData
);
```

This function retrieves the received CAN message.

It provides:

- Received CAN identifier through `RxHeader`.
- Frame information through `RxHeader`.
- Actual received bytes through `RxData`.

## 6.9 Complete CAN Receive Interrupt Flow

The following diagram summarizes the complete operation.

```text
          STM32 CAN INITIALIZATION
                    |
                    v
             Configure CAN
                    |
                    v
            Configure Filter
                    |
                    v
              Start CAN
                    |
                    v
        Activate CAN Notification
                    |
                    v
           Enable NVIC Interrupt
                    |
                    v
             CAN Bus Active
                    |
                    v
          CAN Message Arrives
                    |
                    v
            Message in FIFO 0
                    |
                    v
          Interrupt is Generated
                    |
                    v
          CAN1_RX0_IRQHandler()
                    |
                    v
          HAL_CAN_IRQHandler()
                    |
                    v
 HAL_CAN_RxFifo0MsgPendingCallback()
                    |
                    v
         HAL_CAN_GetRxMessage()
                    |
                    v
          Message Retrieved
```

## 6.10 CAN Loopback Interrupt Mode

Loopback mode allows the STM32 CAN peripheral to transmit a message internally and receive it without requiring an external CAN bus connection.

It is useful for testing CAN transmission and reception.

When interrupt mode is enabled, the received loopback message can trigger the FIFO 0 message-pending interrupt.

### Loopback Interrupt Operation

```text
           STM32 CAN PERIPHERAL
                    |
                    v
              TX Mailbox
                    |
                    v
             Loopback Mode
                    |
                    v
             RX Acceptance
                 Filter
                    |
                    v
              Receive FIFO
                    |
                    v
              CAN Interrupt
                    |
                    v
            HAL Callback
                    |
                    v
           Retrieve Message
```

### Implementation Steps

1. Configure CAN in loopback mode.
2. Configure an acceptance filter.
3. Start the CAN peripheral.
4. Activate FIFO 0 message-pending notification.
5. Transmit a CAN frame.
6. Allow the internal loopback frame to reach the receive FIFO.
7. The interrupt is generated.
8. The HAL callback retrieves the received message.

## 6.11 Important HAL Functions Used in CAN Interrupt Mode

| HAL Function | Purpose |
|---|---|
| `HAL_CAN_Init()` | Initializes CAN peripheral. |
| `HAL_CAN_ConfigFilter()` | Configures acceptance filtering. |
| `HAL_CAN_Start()` | Starts CAN operation. |
| `HAL_CAN_ActivateNotification()` | Enables selected CAN notifications. |
| `HAL_CAN_AddTxMessage()` | Adds a message to a transmit mailbox. |
| `HAL_CAN_IRQHandler()` | Handles CAN peripheral interrupts. |
| `HAL_CAN_GetRxMessage()` | Retrieves a received message. |
| `HAL_CAN_RxFifo0MsgPendingCallback()` | Callback for FIFO 0 message-pending events. |
