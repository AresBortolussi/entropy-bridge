-- CRC-32/ISO-HDLC, byte stream, reflected polynomial 0xEDB88320.
-- start resets state; a simultaneous valid byte is the first byte of that stream.
-- crc_out is the finalized CRC for bytes accepted up to the preceding clock edge.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
entity stream_crc32 is
  port (clk, reset, start, valid : in std_logic;
        data : in std_logic_vector(7 downto 0);
        crc_out : out std_logic_vector(31 downto 0));
end entity;
architecture rtl of stream_crc32 is
  signal state : unsigned(31 downto 0) := (others=>'1');
begin
  crc_out<=std_logic_vector(not state);
  process(clk)
    variable v : unsigned(31 downto 0);
  begin
    if rising_edge(clk) then
      if reset='1' then state<=(others=>'1');
      else
        v:=state;
        if start='1' then v:=(others=>'1');end if;
        if valid='1' then
          v:=v xor resize(unsigned(data),32);
          for i in 0 to 7 loop
            if v(0)='1' then v:=shift_right(v,1) xor unsigned'(x"EDB88320");
            else v:=shift_right(v,1);end if;
          end loop;
        end if;
        state<=v;
      end if;
    end if;
  end process;
end architecture;
