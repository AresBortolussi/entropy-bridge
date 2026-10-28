-- Gain-2 four-tap boxcar, coefficients 0.5 in Q1.15, matching eb_fir4_process.
-- One elastic output register; history advances only on an accepted input.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
entity stream_fir4 is
  port (clk, reset : in std_logic;
        in_valid : in std_logic; in_ready : out std_logic;
        sample_in : in signed(15 downto 0);
        out_valid : out std_logic; out_ready : in std_logic;
        sample_out : out signed(15 downto 0));
end;
architecture rtl of stream_fir4 is
  type history_t is array(0 to 2) of signed(15 downto 0);
  signal history : history_t := (others=>(others=>'0'));
  signal occupied : std_logic := '0';
  signal result : signed(15 downto 0) := (others=>'0');
begin
  in_ready <= (not occupied or out_ready) and not reset;
  out_valid <= occupied;
  sample_out <= result;
  process(clk)
    variable total, acc, rounded : integer;
  begin
    if rising_edge(clk) then
      if reset='1' then
        history <= (others=>(others=>'0')); occupied <= '0'; result <= (others=>'0');
      elsif occupied='0' or out_ready='1' then
        occupied <= in_valid;
        if in_valid='1' then
          total := to_integer(sample_in)+to_integer(history(0))+to_integer(history(1))+to_integer(history(2));
          acc := total*16384;
          rounded := acc/32768;
          if (acc rem 32768)>=16384 or (acc rem 32768)<= -16384 then
            if acc>=0 then rounded:=rounded+1; else rounded:=rounded-1; end if;
          end if;
          if rounded>32767 then rounded:=32767; end if;
          if rounded< -32768 then rounded:= -32768; end if;
          result<=to_signed(rounded,16);
          history(2)<=history(1);history(1)<=history(0);history(0)<=sample_in;
        end if;
      end if;
    end if;
  end process;
end;
