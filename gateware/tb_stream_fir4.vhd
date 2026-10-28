library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.textio.all;
use std.env.all;
entity tb_stream_fir4 is end;
architecture sim of tb_stream_fir4 is
 signal clk : std_logic := '0';
 signal reset,iv,ir,ov,orr : std_logic := '0';
 signal x,y : signed(15 downto 0) := (others=>'0');
begin
 clk<=not clk after 5 ns;
 dut: entity work.stream_fir4 port map(clk,reset,iv,ir,x,ov,orr,y);
 process
   file vectors : text open read_mode is "fir_vectors.txt";
   variable row : line;
   variable r,v,ready,input,expected_valid,expected : integer;
 begin
   while not endfile(vectors) loop
     readline(vectors,row);
     read(row,r);read(row,v);read(row,ready);read(row,input);read(row,expected_valid);read(row,expected);
     if r=1 then reset<='1';else reset<='0';end if;
     if v=1 then iv<='1';else iv<='0';end if;
     if ready=1 then orr<='1';else orr<='0';end if;
     x<=to_signed(input,16);
     wait until falling_edge(clk);
     assert (ov='1')=(expected_valid=1) report "FIR valid mismatch" severity failure;
     if expected_valid=1 then
       assert to_integer(y)=expected report "FIR C oracle mismatch" severity failure;
     end if;
   end loop;
   report "FIR C oracle, stalls, reset and saturation passed";stop;
 end process;
end;
