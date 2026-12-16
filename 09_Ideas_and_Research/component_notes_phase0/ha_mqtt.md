# ha_mqtt

Query: Home Assistant MQTT discovery: discovery topic format homeassistant/<component>/<node_id>/<object_id>/config, required fields (unique_id, device block, availability topic with LWT), recommended retain flags, and how to expose a button, switch, number (volume) and sensor (next prayer) entity. Give Home Assistant documentation links.

Home Assistant uses MQTT discovery to automatically configure devices via messages sent to the broker. Discovery topics follow the format homeassistant/<component>/[<node_id>/]<object_id>/config [1]. For unique identification and device association, include a unique_id and a device block containing identifiers and a name [1]. Using retained messages for discovery payloads is recommended to ensure state restoration after restarts, though this can create ghost entities [1]. Availability is managed via an availability_topic (or list) which tracks the entity's status [1].

To expose entities, send JSON payloads to their respective config topics:

Button: Component platform button, requires a command_topic [2].
Switch: Component platform switch, requires state_topic and command_topic [3].
Number (e.g., volume): Component platform number, requires a state_topic and command_topic to sync values [4].
Sensor (e.g., next prayer): Component platform sensor, requires a state_topic [5][6].

For full integration details, visit the official Home Assistant MQTT documentation at https://www.home-assistant.io/integrations/mqtt.

Sources:
- MQTT
  https://www.home-assistant.io/integrations/mqtt
- MQTT button
  https://www.home-assistant.io/integrations/button.mqtt/
- MQTT Switch
  https://www.home-assistant.io/integrations/switch.mqtt/
- MQTT Number
  https://www.home-assistant.io/integrations/number.mqtt/
- MQTT Sensor
  https://www.home-assistant.io/integrations/sensor.MQTT