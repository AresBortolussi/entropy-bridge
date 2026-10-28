-- Experimental binary-source health monitor. Thresholds are LAB parameters,
-- not validated entropy estimates or a claim of SP 800-90B compliance.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
entity health_monitor is
  generic (RUN_LIMIT : positive := 32; WINDOW_SIZE : positive := 512;
           APT_LIMIT : positive := 400; STARTUP_SAMPLES : positive := 1024);
  port (clk, reset, sample_valid, sample_bit : in std_logic;
        ready, failed : out std_logic);
end entity;
architecture rtl of health_monitor is
  signal fault : std_logic := '0';
  signal previous, reference : std_logic := '0';
  signal have_sample : boolean := false;
  signal run_count : natural range 0 to RUN_LIMIT := 0;
  signal window_count : natural range 0 to WINDOW_SIZE-1 := 0;
  signal matches : natural range 0 to WINDOW_SIZE := 0;
  signal startup : natural range 0 to STARTUP_SAMPLES := 0;
begin
  assert RUN_LIMIT >= 2 and APT_LIMIT < WINDOW_SIZE severity failure;
  failed <= fault;
  ready <= '1' when startup=STARTUP_SAMPLES and fault='0' else '0';
  process(clk)
    variable next_run, next_matches : natural;
  begin
    if rising_edge(clk) then
      if reset='1' then
        fault<='0'; previous<='0'; reference<='0'; have_sample<=false;
        run_count<=0;window_count<=0;matches<=0;startup<=0;
      elsif sample_valid='1' and fault='0' then
        if have_sample and sample_bit=previous then next_run:=run_count+1;
        else next_run:=1; end if;
        have_sample<=true;previous<=sample_bit;
        if next_run>=RUN_LIMIT then fault<='1';run_count<=RUN_LIMIT;
        else run_count<=next_run;end if;
        if window_count=0 then
          reference<=sample_bit;next_matches:=1;
        elsif sample_bit=reference then next_matches:=matches+1;
        else next_matches:=matches;end if;
        matches<=next_matches;
        if next_matches>APT_LIMIT then fault<='1';end if;
        if window_count=WINDOW_SIZE-1 then window_count<=0;
        else window_count<=window_count+1;end if;
        if startup<STARTUP_SAMPLES then startup<=startup+1;end if;
      end if;
    end if;
  end process;
end architecture;
