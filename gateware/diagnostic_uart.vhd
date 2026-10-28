-- Portable synchronous diagnostic profile, NOT a board-specific physical source.
-- Board integration must supply synchronized reset/sample/control and constraints.
library ieee;
use ieee.std_logic_1164.all;
entity diagnostic_uart is
 generic(CLOCKS_PER_BIT : positive := 234; SIMULATED_SOURCE : boolean := true);
 port(clk,reset : in std_logic; sample : in std_logic_vector(7 downto 0);
      sample_valid,health_ok : in std_logic; sample_ready : out std_logic; tx : out std_logic);
end;
architecture rtl of diagnostic_uart is
 signal data : std_logic_vector(7 downto 0);
 signal valid,ready : std_logic;
begin
 packetizer:entity work.diagnostic_packetizer generic map(SIMULATED_SOURCE)
  port map(clk,reset,sample,sample_valid,health_ok,sample_ready,data,valid,ready);
 transmitter:entity work.uart_tx generic map(CLOCKS_PER_BIT)
  port map(clk,reset,data,valid,ready,tx);
end;
