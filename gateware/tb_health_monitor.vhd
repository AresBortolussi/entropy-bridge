library ieee;
use ieee.std_logic_1164.all;
use std.env.all;
entity tb_health_monitor is end;
architecture sim of tb_health_monitor is
 signal clk : std_logic:='0';
 signal reset,valid,bit_in,ready,failed : std_logic:='0';
begin
 clk<=not clk after 5 ns;
 dut:entity work.health_monitor generic map(4,8,6,16)
 port map(clk,reset,valid,bit_in,ready,failed);
 process
 begin
  reset<='1'; wait until falling_edge(clk);reset<='0';valid<='1';
  for i in 0 to 15 loop
   if i mod 2=0 then bit_in<='0';else bit_in<='1';end if;
   wait until falling_edge(clk);
  end loop;
  assert ready='1' and failed='0' report "startup gate failed" severity failure;
  bit_in<='1';
  for i in 0 to 4 loop wait until falling_edge(clk);end loop;
  assert failed='1' and ready='0' report "stuck source not blocked" severity failure;
  bit_in<='0';wait until falling_edge(clk);
  assert failed='1' report "failure must latch" severity failure;
  reset<='1';wait until falling_edge(clk);
  assert failed='0' and ready='0' report "reset failed" severity failure;
  report "health monitor test passed";
  stop;
 end process;
end architecture;
