# Secure-V2V-Communication-System-with-Hardware-Accelerated-Authentication-and-Encryption

## Project overview

This capstone VLSI project demonstrates a vehicle-to-vehicle (V2V) communication prototype using a Xilinx ZedBoard. It combines a programmable-logic design with an embedded processing system and a PC-assisted demonstration. The project covers RTL development, simulation, synthesis, FPGA implementation, timing analysis and a working demonstration.

## What the prototype does

The demonstration models communication between two vehicle nodes. The setup includes Vehicle A, Vehicle B, a PC running a Python bridge and the ZedBoard. Representative safety messages are exchanged during the demonstration. The report records a successful end-to-end demonstration using five messages.

The project is a laboratory prototype. It does not establish performance with a production automotive V2X radio.

## Hardware and software

| Item | Specification |
| --- | --- |
| FPGA board | Digilent ZedBoard |
| Device | Zynq-7000, `xc7z020clg484-1` |
| FPGA tool | Vivado 2025.2 |
| Processing platform | Zynq processing system and programmable logic |
| Hardware interface | AXI4-Lite |
| Demonstration tools | Python PC bridge and UART connections |
| Configured clock | 20 MHz |
| Clock period | 50 ns |

## Execution and demonstration

1. Develop and simulate the RTL in Vivado to check expected behavior.
2. Integrate the hardware design with the Zynq processing system in the Vivado block design.
3. Run synthesis and review resource utilization.
4. Run implementation and check the timing summary at the configured 20 MHz clock.
5. Generate the bitstream and hardware platform after timing closure.
6. Run the embedded application on the ZedBoard and connect the vehicle-node demonstration through the PC bridge.
7. Observe the demonstration output as the representative messages are exchanged.

## FPGA results

| Metric | Reported result |
| --- | --- |
| RTL simulation | Passed |
| Synthesis | Passed |
| LUT usage | Approximately 3,835 |
| Flip-flop usage | Approximately 1,676 |
| Operating frequency | 20 MHz |
| Timing closure | Passed |
| Bitstream generation | Complete |
| End-to-end demonstration | Completed |

## Timing analysis

| Metric | Reported result |
| --- | --- |
| Worst negative slack (WNS) | +2.161 ns |
| Total negative slack (TNS) | 0 ns |
| Worst hold slack (WHS) | +0.014 ns |
| Setup, hold and pulse-width violations | None reported |

The resource figures are approximate and describe the RTL block reported in the project report. Complete integrated FPGA resource usage and throughput measurements remain future work.

## Project scope

The report demonstrates the prototype at the configured clock frequency. Further evaluation would be needed for production automotive deployment and integrated performance measurement.

## Documentation

The project report contains the design background, simulation and implementation results, timing analysis and demonstration observations.
