library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.env.all;
entity tb_stream_crc32 is end;
architecture sim of tb_stream_crc32 is
  signal clk : std_logic:='0';
  signal reset,start,valid : std_logic:='0';
  signal data : std_logic_vector(7 downto 0):=(others=>'0');
  signal crc : std_logic_vector(31 downto 0);
  constant message : string:="123456789";
begin
  clk<=not clk after 5 ns;
  dut:entity work.stream_crc32 port map(clk,reset,start,valid,data,crc);
  process
  begin
    reset<='1';wait until falling_edge(clk);reset<='0';
    assert crc=x"00000000" report "empty CRC mismatch" severity failure;
    for i in message'range loop
      valid<='1';
      if i=message'low then start<='1';else start<='0';end if;
      data<=std_logic_vector(to_unsigned(character'pos(message(i)),8));
      wait until falling_edge(clk);
    end loop;
    valid<='0';start<='0';
    assert crc=x"CBF43926" report "CRC reference vector mismatch" severity failure;
    wait until falling_edge(clk);
    assert crc=x"CBF43926" report "idle changed CRC" severity failure;
    start<='1';wait until falling_edge(clk);
    assert crc=x"00000000" report "new stream reset mismatch" severity failure;
    report "stream CRC test passed";stop;
  end process;
end architecture;
