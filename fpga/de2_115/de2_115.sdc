create_clock -name CLOCK_50 -period 20.000 [get_ports {CLOCK_50}]
derive_clock_uncertainty

# Asynchronous inputs terminate at synchronizers. Keep internal paths timed.
set_false_path -from [get_ports {KEY[*] SW[*] UART_RXD}]
# No synchronous external receiver on the LEDs, the RS-232 line or JP5.
set_false_path -to [get_ports {LEDG[*] LEDR[*] UART_TXD GPIO[*] DAC[*] DAC_SYNC}]
