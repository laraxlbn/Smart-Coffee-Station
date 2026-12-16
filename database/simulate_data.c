#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <mosquitto.h>

int main(void) {
    srand(time(NULL));

    mosquitto_lib_init();

    struct mosquitto *mqtt =
        mosquitto_new("database-simulator", true, NULL);

    if (mqtt == NULL) {
        mosquitto_lib_cleanup();
        return 1;
    }

    if (mosquitto_connect(mqtt, "localhost", 1883, 60)
        != MOSQ_ERR_SUCCESS) {
        printf("MQTT-Verbindung fehlgeschlagen!\n");
        mosquitto_destroy(mqtt);
        mosquitto_lib_cleanup();
        return 1;
    }

    mosquitto_loop_start(mqtt);

    printf("MQTT verbunden!\n");

    while (1) {
        char sensors[512];
        char status[512];
        char timestamp[32];

        time_t now = time(NULL);
        strftime(timestamp, sizeof(timestamp),
                 "%Y-%m-%dT%H:%M:%SZ", gmtime(&now));

        double weight = (2000 + rand() % 10501) / 10.0;
        bool cup = rand() % 2;

        snprintf(sensors, sizeof(sensors),
            "{\"device_id\":\"coffee-station-01\","
            "\"timestamp\":\"%s\","
            "\"cup_present\":%s,"
            "\"bean_weight_g\":%.1f}",
            timestamp, cup ? "true" : "false", weight);

        snprintf(status, sizeof(status),
            "{\"device_id\":\"coffee-station-01\","
            "\"timestamp\":\"%s\","
            "\"status\":\"idle\","
            "\"wifi_connected\":true,"
            "\"mqtt_connected\":true}", timestamp);

        int result1 = mosquitto_publish(mqtt, NULL,
            "smartcoffee/coffee-station-01/sensors",
            (int)strlen(sensors), sensors, 0, false);

        int result2 = mosquitto_publish(mqtt, NULL,
            "smartcoffee/coffee-station-01/status",
            (int)strlen(status), status, 0, false);

        if (result1 == MOSQ_ERR_SUCCESS &&
            result2 == MOSQ_ERR_SUCCESS) {
            printf("Testdaten an MQTT uebergeben!\n");
            printf("%s\n", sensors);
        } else {
            printf("Fehler beim Senden!\n");
        }

        sleep(5);
    }

    return 0;
}
