# Secure-V2V-Communication-System-with-Hardware-Accelerated-Authentication-and-Encryption

## Project overview

A VLSI project exploring a hardware implementation of vehicle-to-vehicle (V2V) communication. The project demonstrates RTL simulation, synthesis, FPGA implementation and timing analysis.

## Hardware and tools

| Item | Specification |
| --- | --- |
| FPGA board | ZedBoard |
| FPGA device | Zynq-7000, `xc7z020clg484-1` |
| Design tool | Vivado 2025.2 |
| Configured clock | 20 MHz |
| Clock period | 50 ns |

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

The report records the following final timing results at 20 MHz.

| Metric | Reported result |
| --- | --- |
| Worst negative slack (WNS) | +2.161 ns |
| Total negative slack (TNS) | 0 ns |
| Worst hold slack (WHS) | +0.014 ns |
| Setup, hold and pulse-width violations | None reported |

The report states that the specified timing constraints were met and that the bitstream and hardware platform were generated successfully.

## Implementation workflow

1. Open the project in Vivado.
2. Run behavioral simulation and review the testbench results.
3. Run synthesis and inspect the utilization report.
4. Run implementation and review the timing summary.
5. Generate the bitstream after timing constraints are met.

## Results notes

The figures above are reported project results. The supplied Vivado timing screenshot shows that all specified timing constraints were met. Resource counts are approximate and apply to the reported RTL block. The report identifies complete integrated FPGA resource usage and throughput measurement as future work.

## Documentation

Refer to the project report for the design background and implementation results.
