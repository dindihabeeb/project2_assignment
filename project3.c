// Project 3: Callback-Based Device Monitoring Simulator
// Custom callback: alert_monitor (warns when a reading is outside the safe range)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TEMP 0
#define PRESSURE 1
#define BATTERY 2

struct Device {
    char name[30];
    int type;
    union {
        float temperature;
        int pressure;
        float voltage;
    } reading;
};

// callbacks

void temperature_monitor(struct Device *d) {
    printf("[TEMP]     %s %.1f C\n", d->name, d->reading.temperature);
}

void pressure_monitor(struct Device *d) {
    printf("[PRESSURE] %s %d kPa\n", d->name, d->reading.pressure);
}

void battery_monitor(struct Device *d) {
    printf("[BATTERY]  %s %.2f V\n", d->name, d->reading.voltage);
}

// my custom callback: checks if the reading is in a safe range
void alert_monitor(struct Device *d) {
    if (d->type == TEMP && d->reading.temperature > 40.0) {
        printf("ALERT: %s is overheating (%.1f C)\n", d->name, d->reading.temperature);
    }
    else if (d->type == PRESSURE && d->reading.pressure > 90) {
        printf("ALERT: %s pressure too high (%d kPa)\n", d->name, d->reading.pressure);
    }
    else if (d->type == BATTERY && d->reading.voltage < 3.3) {
        printf("ALERT: %s battery low (%.2f V)\n", d->name, d->reading.voltage);
    }
    else {
        printf("OK:    %s is within safe range\n", d->name);
    }
}

// takes a device and a callback function and runs it
void process_device(struct Device *d, void (*callback)(struct Device *)) {
    callback(d);
}

int main(void) {
    srand(time(NULL));

    printf("Student ID: ALU006666\n");
    printf("Custom Callback: alert_monitor\n\n");

    int n = 10;

    // dynamically allocate the array of devices
    struct Device *devices = malloc(n * sizeof(struct Device));
    if (devices == NULL) {
        printf("malloc failed\n");
        return 1;
    }

    // simulate 10 random device readings
    for (int i = 0; i < n; i++) {
        int type = rand() % 3;
        devices[i].type = type;

        if (type == TEMP) {
            sprintf(devices[i].name, "TempSensor%d", i + 1);
            devices[i].reading.temperature = 20.0 + rand() % 300 / 10.0; // 20.0 to 49.9
        }
        else if (type == PRESSURE) {
            sprintf(devices[i].name, "PressGauge%d", i + 1);
            devices[i].reading.pressure = 50 + rand() % 60; // 50 to 109
        }
        else {
            sprintf(devices[i].name, "Battery%d", i + 1);
            devices[i].reading.voltage = 3.0 + rand() % 15 / 10.0; // 3.0 to 4.4
        }
    }

    // show all readings, picking the right callback for each type
    printf("Device readings:\n");
    for (struct Device *p = devices; p < devices + n; p++) { // pointer traversal
        if (p->type == TEMP) {
            process_device(p, temperature_monitor);
        } else if (p->type == PRESSURE) {
            process_device(p, pressure_monitor);
        } else {
            process_device(p, battery_monitor);
        }
    }

    // run my custom callback on every device
    printf("\nSafety check (custom callback):\n");
    for (struct Device *p = devices; p < devices + n; p++) {
        process_device(p, alert_monitor);
    }

    free(devices);
    printf("\nDone.\n");
    return 0;
}
