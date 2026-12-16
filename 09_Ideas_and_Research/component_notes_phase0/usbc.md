# usbc

Query: USB Type-C sink-only device design for USB 2.0 with 5V power: required CC1/CC2 Rd resistor value (5.1k) per USB Type-C specification, how a sink can detect source current advertisement (Default/1.5A/3A) by measuring CC voltage thresholds, recommended ESD protection IC for D+/D- (USBLC6-2SC6 datasheet key specs), and common 16-pin USB-C receptacle part numbers (GCT USB4105-GF-A, Korean Hroparts TYPE-C-31-M-12) with datasheet links.

For a 5V USB Type-C sink-only device, you must terminate both CC1 and CC2 pins to ground using individual 5.1 kΩ (±10% or better) resistors [1][2][3]. To detect current advertisements, you monitor the voltage on the CC pin; a 10% tolerance resistor allows you to distinguish between Default (0.277V–0.612V), 1.5A (0.746V–1.164V), and 3.0A (1.369V–2.042V) advertisements by comparing the measured voltage against these defined thresholds [4].

For ESD protection, the STMicroelectronics USBLC6-2SC6 is a common steering array used to protect USB 2.0 D+/D- lines [2]. Key specifications include a low capacitance (typically 3.5 pF) to maintain signal integrity for high-speed data and a low clamping voltage to protect sensitive ICs [2].

Recommended 16-pin USB-C receptacle part numbers:
GCT USB4105-GF-A [5][6]
Korean Hroparts TYPE-C-31-M-12 [5]

When implementing these, ensure your PCB footprint design accounts for the short pin length (0.9mm) of the Hroparts connector to prevent mechanical detachment [5].

Sources:
- Type-C Cable and Connector
  https://usb.org/sites/default/files/USB%20Type-C%20Spec%20R2.0%20-%20August%202019.pdf
- USB-C sink | copperlayer.ai
  https://copperlayer.ai/boards/usb-c-sink/
- An Engineer’s Guide to USB Type-C®
  Texas Instruments, Incorporated [SLYY228,*]
  https://www.ti.com/lit/eb/slyy228/slyy228.pdf
- Type-C Cable and Connector
  Brad Saunders
  https://e2e.ti.com/cfs-file/__key/communityserver-discussions-components-files/196/USB-Type_2D00_C-Spec-R2.4-_2D00_-October-2024.pdf
- README.md
  https://github.com/jenschr/USB-C-Connectors/blob/master/README.md