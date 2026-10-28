-- Protocol EB01, one-byte diagnostic payload. Never a production entropy source.
-- Synchronous input only. Backpressure propagates to sample_ready; no hidden drops.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
entity diagnostic_packetizer is
 generic(SIMULATED_SOURCE : boolean := true);
 port(clk,reset : in std_logic; sample : in std_logic_vector(7 downto 0);
      sample_valid,health_ok : in std_logic; sample_ready : out std_logic;
      data : out std_logic_vector(7 downto 0); valid : out std_logic; ready : in std_logic);
end;
architecture rtl of diagnostic_packetizer is
 type packet_t is array(0 to 20) of std_logic_vector(7 downto 0);
 signal packet : packet_t := (others=>(others=>'0'));
 signal occupied : std_logic := '0';
 signal index : natural range 0 to 20 := 0;
 signal sequence_number : unsigned(31 downto 0) := (others=>'0');
begin
 sample_ready<=not occupied and not reset;
 valid<=occupied and not reset;
 data<=packet(index);
 process(clk)
  variable frame : packet_t;
  variable crc : unsigned(31 downto 0);
 begin
  if rising_edge(clk) then
   if reset='1' then occupied<='0';index<=0;sequence_number<=(others=>'0');
   elsif occupied='1' then
    if ready='1' then
     if index=20 then occupied<='0';index<=0;else index<=index+1;end if;
    end if;
   elsif sample_valid='1' then
    frame:=(others=>(others=>'0'));
    frame(0):=x"45";frame(1):=x"42";frame(2):=x"30";frame(3):=x"31";
    frame(4):=x"01";
    for j in 0 to 3 loop frame(8+j):=std_logic_vector(sequence_number(j*8+7 downto j*8));end loop;
    frame(12)(0):=health_ok;
    if SIMULATED_SOURCE then frame(12)(1):='1';end if;
    frame(16):=sample;
    crc:=(others=>'1');
    for j in 0 to 16 loop
     crc:=crc xor resize(unsigned(frame(j)),32);
     for bit_index in 0 to 7 loop
      if crc(0)='1' then crc:=shift_right(crc,1) xor unsigned'(x"EDB88320");
      else crc:=shift_right(crc,1);end if;
     end loop;
    end loop;
    crc:=not crc;
    for j in 0 to 3 loop frame(17+j):=std_logic_vector(crc(j*8+7 downto j*8));end loop;
    packet<=frame;occupied<='1';index<=0;sequence_number<=sequence_number+1;
   end if;
  end if;
 end process;
end;
