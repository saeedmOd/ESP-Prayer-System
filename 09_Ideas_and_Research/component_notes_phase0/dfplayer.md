# dfplayer

Query: DFPlayer Mini (DFRobot DFR0299) BUSY pin behaviour: is BUSY low while playing and high when idle, what voltage level does BUSY output (3.3V logic?), DFPlayer supply voltage range 3.2-5V, recommended 1k series resistor on RX when driven from 5V or 3.3V MCU, and typical current consumption while playing through the onboard amplifier. Give DFRobot wiki / datasheet links.

The DFPlayer Mini (DFR0299) BUSY pin is logic low (typically <800mV) while playing and logic high (~3.3V) when idle or paused [1][2]. All logic pins, including BUSY, operate at 3.3V levels [3][1][2].

The supply voltage range is 3.2V to 5.0V [4][5][6]. When using a 5V MCU, a 1k resistor in series with the DFPlayer RX pin is recommended to protect the 3.3V input and reduce noise [6][7][2]. Typical current consumption is approximately 20mA when idle and can rise to several hundred milliamps during playback, depending on volume and speaker load [1][2].

Datasheet/Wiki:
https://dfimg.dfrobot.com/wiki/20532/DFR0299_mp3-player-module_datasheet_V1.0.pdf [4]
https://wiki.dfrobot.com/dfr0299/ [6]

Sources:
- DFPLayer
  https://dfimg.dfrobot.com/wiki/20532/DFR0299_mp3-player-module_datasheet_V1.0.pdf
- DFPlayer Mini MP3 Module for Arduino & ESP32 Projects | DFRobot Wiki
  https://wiki.dfrobot.com/dfr0299/
- El cheapo modules, part 21: stamp-sized audio player - December 2018 - Silicon Chip Online
  https://www.siliconchip.com.au/Issue/SC/2018/December/El+cheapo+modules%2C+part+21%3A+stamp-sized+audio+player
- The DFPlayer Mini from DFRobot
  Joseph SARDIN | 2024-09-19
  https://bigsoundbank.com/articles/df-player-mini-f104.html
- DFPlayer Mini Logic Levels- DFRobot Forum
  Bart.Braun | 2023-07-09
  https://www.dfrobot.com/forum/topic/321531