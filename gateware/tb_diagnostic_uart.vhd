library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.textio.all;
use std.env.all;
entity tb_diagnostic_uart is end;
architecture sim of tb_diagnostic_uart is
 signal clk : std_logic := '0';
 signal reset,valid,ready : std_logic := '0';
 signal sample : std_logic_vector(7 downto 0) := x"A5";
 signal tx : std_logic;
 constant period : time := 10 ns;
 constant bit_period : time := 40 ns;
begin
 clk<=not clk after period/2;
 dut:entity work.diagnostic_uart generic map(4,true) port map(clk,reset,sample,valid,'1',ready,tx);
 process
 begin
  reset<='1';wait until falling_edge(clk);reset<='0';valid<='1';
  wait until falling_edge(clk);valid<='0';
  wait until ready='1';wait until falling_edge(clk);sample<=x"5A";valid<='1';
  wait until falling_edge(clk);valid<='0';wait;
 end process;
 process
  file wire : text open write_mode is "diagnostic_wire.txt";
  variable row : line;
  variable value : std_logic_vector(7 downto 0);
 begin
  for byte_index in 0 to 41 loop
   wait until falling_edge(tx);
   wait for bit_period/2;
   assert tx='0' report "UART start bit mismatch" severity failure;
   for bit_index in 0 to 7 loop
    wait for bit_period;value(bit_index):=tx;
   end loop;
   wait for bit_period;
   assert tx='1' report "UART stop bit mismatch" severity failure;
   write(row,to_integer(unsigned(value)));writeline(wire,row);
  end loop;
  report "Diagnostic UART serialized two EB01 frames";stop;
 end process;
end;
