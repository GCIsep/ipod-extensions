/* SPDX-License-Identifier: GPL-3.0-only */
/* Apple 2.0.5 firmware: the Alarms service's sleep timer, as the RepriseOS SDK
 * names it (the same firmware build: its addresses match the RevisionOS SDK's). */
#ifndef OSOS_SLEEP_H
#define OSOS_SLEEP_H
#include <stdint.h>
void *AlarmsService_Get(void);
void AlarmsService_SelectSleepTimer(void *service, uint32_t choice);
#define App_sleep_timer_remaining 0x49c
#define AlarmsService_sleep_timer_choice 0x48
#define AlarmsService_sleep_timer_choices 0x90
#define AlarmsService_sleep_timer_choice_count 0x94
#define SleepTimerChoice_minutes 0x4
#define SleepTimerChoice_bytes 0x8
#endif
