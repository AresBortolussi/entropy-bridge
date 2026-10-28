-- Synchronous 8N1 UART, integer clock divider; ready/valid byte interface.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
entity uart_tx is
 generic(CLOCKS_PER_BIT : positive := 234);
 port(clk,reset : in std_logic; data : in std_logic_vector(7 downto 0);
      valid : in std_logic; ready : out std_logic; tx : out std_logic);
end;
architecture rtl of uart_tx is
 signal bits : std_logic_vector(9 downto 0) := (others=>'1');
 signal busy : std_logic := '0';
 signal ticks : natural range 0 to CLOCKS_PER_BIT-1 := 0;
 signal index : natural range 0 to 9 := 0;
begin
 ready<=not busy and not reset;
 tx<=bits(index) when busy='1' else '1';
 process(clk)
 begin
  if rising_edge(clk) then
   if reset='1' then busy<='0';ticks<=0;index<=0;bits<=(others=>'1');
   elsif busy='0' then
    if valid='1' then bits<='1' & data & '0';busy<='1';ticks<=0;index<=0;end if;
   elsif ticks=CLOCKS_PER_BIT-1 then
    ticks<=0;
    if index=9 then busy<='0';index<=0;else index<=index+1;end if;
   else ticks<=ticks+1;
   end if;
  end if;
 end process;
end;
