# Datenbank – Smart Coffee Station

## 1. Ziel

Die Datenbank dient zur Speicherung und Verwaltung von Sensordaten, Statusmeldungen, Steuerbefehlen und Ereignissen der Smart Coffee Station.

Als Datenbank wird InfluxDB verwendet, da sie besonders für zeitabhängige Daten geeignet ist.

## 2. Verwendete Technologien

- InfluxDB – Speicherung der Daten
- Node-RED – Verarbeitung und Übertragung der Daten
- MQTT – Kommunikation mit dem ESP32
- Grafana – Visualisierung der gespeicherten Daten
- Docker – Bereitstellung der Dienste
- Python – Simulation und Test der Datenbank

## 3. Datenbankkonfiguration

- Organisation: smartcoffee
- Bucket: coffee_data
- Port: 8086
- Authentifizierung: API Token

## 4. Vorgeschlagene Datenbankstruktur

Die Daten werden in fünf Measurements unterteilt:

| Measurement | Beschreibung |
|---|---|
| sensors | Speicherung der Sensordaten |
| station_status | Speicherung des Betriebs- und Verbindungsstatus |
| commands | Speicherung der Steuerbefehle |
| command_ack | Speicherung der Bestätigungen und Ablehnungen |
| events | Speicherung von Ereignissen und Fehlermeldungen |

## 5. Geräteidentifikation und Zeitstempel

Jede Coffee Station besitzt eine eindeutige Geräte-ID, beispielsweise coffee-station-01.

Die Geräte-ID ermöglicht die Zuordnung der gespeicherten Daten zur jeweiligen Station. Zeitstempel ermöglichen eine zeitliche Auswertung der Messwerte und Ereignisse.

## 6. Datensicherheit

Der Zugriff auf die Datenbank erfolgt über API Tokens mit entsprechenden Berechtigungen.

Passwörter und API Tokens werden nicht auf GitHub veröffentlicht.

## 7. Test und Integration

Die Datenbank wird zunächst mit simulierten Daten getestet. Anschließend erfolgt die Integration mit Node-RED und dem ESP32.

Die gespeicherten Daten sollen über Grafana visualisiert werden.

Die genaue Datenbankstruktur wird mit dem Backend-Team abgestimmt.
## Implementierungsstand – 08.12.2026

### Implementiert und getestet

- Speicherung von Sensor- und Statusdaten in InfluxDB
- MQTT-Kommunikation über Mosquitto
- Verarbeitung und Validierung der Daten in Node-RED
- Ablehnung negativer Gewichtswerte
- Speicherung des MQTT-Zeitstempels
- Python-Simulation mit Float-Datentyp
- Visualisierung der Daten in Grafana
- Anzeige des Offline-Status
- Export des Node-RED-Flows und Grafana-Dashboards

### Noch offen

- Integration mit dem echten ESP32
- Speicherung von Befehlen, Bestätigungen und Ereignissen
- Automatische Offline-Erkennung
- Behandlung doppelter MQTT-Nachrichten

Die bisherigen Tests wurden mit simulierten Daten durchgeführt.

### Einrichtung für Teammitglieder

Den Node-RED-Flow importieren und das Paket
node-red-contrib-influxdb installieren.
Den eigenen InfluxDB-Token konfigurieren.
Das Grafana-Dashboard importieren und die lokale
InfluxDB-Datenquelle zuordnen.

## C-Testprogramm

Das Programm simulate_data.c wurde in C entwickelt.
Es verwendet die MQTT-Bibliothek libmosquitto.

Alle fünf Sekunden werden simulierte Sensor- und
Statusdaten mit UTC-Zeitstempeln erzeugt und über
MQTT an Node-RED gesendet.

### Voraussetzungen

- Docker
- Laufende Smart-Coffee-Station-Container
- GCC und libmosquitto (im Testcontainer)

### Programm starten

Vom Hauptverzeichnis des Projekts aus:

```sh
docker run --rm -it --name smartcoffee-c-simulator \
--network container:smartcoffee-mosquitto \
-v "$PWD/database:/src:ro" \
alpine:3.22 sh -c 'apk add --no-cache gcc musl-dev mosquitto-dev && gcc -Wall -Wextra /src/simulate_data.c -o /tmp/simulate_data -lmosquitto && exec /tmp/simulate_data'
```

### Programm stoppen

In einem zweiten Terminal:

```sh
docker stop smartcoffee-c-simulator
```

### Testergebnisse

- C-Programm erfolgreich kompiliert.
- MQTT-Verbindung erfolgreich getestet.
- Sensor- und Statusdaten in InfluxDB gespeichert.
- Daten erfolgreich in Grafana visualisiert.

Die Tests wurden lokal mit simulierten Daten durchgeführt.
Die Integration mit dem echten ESP32 und der gemeinsamen VM steht noch aus.

