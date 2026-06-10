# WiFiConnect

WiFiConnect is a lightweight ESP32 helper library designed to simplify WiFi connectivity management.

## Features

- Support for multiple WiFi networks (SSID/password pairs)    
- Automatic selection of the best available known network based on signal strength (RSSI)    
- Blocking connection mode (wait until connected)    
- Non-blocking connection mode    
- Infinite or limited retry attempts    
- Connection status monitoring    
- Detailed WiFi information through the `WifiInfo` structure:
    
    - SSID        
    - IP address        
    - Gateway        
    - DNS        
    - RSSI        
    - Signal quality        
    - MAC address       
    - BSSID        
    - Hostname        
    - Connection time        

## Connection Modes

### Blocking mode

The library continuously attempts to connect until a valid WiFi connection is established.

```cpp
wifiConnectAndCheck(
    WIFI_SSIDS,
    WIFI_PASSWORDS,
    wifiInfo,
    -1,
    DEVICE_HOSTNAME
);
```

### Non-blocking mode with infinite retries

The connection process is handled in the background and retries indefinitely.

```cpp
wifiConnectAndCheck(
    WIFI_SSIDS,
    WIFI_PASSWORDS,
    wifiInfo,
    0,
    DEVICE_HOSTNAME
);
```

### Non-blocking mode with limited retries

The connection process is handled in the background and stops after a specified number of attempts.

```cpp
wifiConnectAndCheck(
    WIFI_SSIDS,
    WIFI_PASSWORDS,
    wifiInfo,
    5,
    DEVICE_HOSTNAME
);
```

## Requirements

- ESP32    
- Arduino Framework    
- PlatformIO or Arduino IDE
    

## License

MIT License