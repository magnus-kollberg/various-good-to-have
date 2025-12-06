#include <stdio.h>

#include <pb_encode.h>
#include <pb_decode.h>

#include "CA0101001/CA0101001.pb.h"
#include "services/event.pb.h"

#define MAX(_a, _b) ((_a) > (_b) ? (_a) : (_b))

#define TIME_STAMP 1707221119

char unique_id_ro[19] = "CA0102001AAA0000020";
char unique_id_rw[19] = "CU0101001AAA0000010";

typedef CA0101001_ROData ROData;
typedef CA0101001_RWData RWData;

#define ROData_init_default CA0101001_ROData_init_default
#define RWData_init_default CA0101001_RWData_init_default

#define ROData_size CA0101001_ROData_size
#define RWData_size CA0101001_RWData_size

#define ROData_fields CA0101001_ROData_fields
#define RWData_fields CA0101001_RWData_fields

typedef Time time_t;
typedef ERROR_SEVERITY error_severity_t;
typedef SerialNr serial_number_t;

#define ERROR_LOG_LEN 40

typedef struct __attribute__((packed))
{
    /* Store file name and line number */
    time_t date;
    uint32_t error_status;
    error_severity_t severity;
    uint8_t error_msg[ERROR_LOG_LEN];
}
error_log_t;

typedef struct __attribute__((packed))
{
    time_t time;
    uint8_t event_type;
}
dev_event_t;

typedef struct __attribute__((packed))
{
    time_t time;
    uint8_t event_type;
    serial_number_t cartridge_id;
    uint16_t event_data;
    /* Alternate data: Used in dose change event for example, to
     * store current and previous value. */
    uint16_t alt_data;
    uint16_t alt_data_2;
}
func_event_t;

void init_ro(ROData *table, int doseToRev_count)
{
    table->has_property = true;
    table->property.has_protobuf_version = true;
    table->property.protobuf_version.major = 99;
    table->property.protobuf_version.minor = 99;
    table->property.has_cartridge_id_key = true;
    table->property.cartridge_id_key.major = 9;
    table->property.cartridge_id_key.minor = 9;
    table->property.has_serial_nr = true;
    memcpy(&table->property.serial_nr.unique_id, &unique_id_ro, sizeof(unique_id_ro));
    table->property.has_production_date = true;
    table->property.production_date.seconds = TIME_STAMP;
    table->property.has_expiry_date = true;
    table->property.expiry_date.seconds = TIME_STAMP + 10000;

    table->has_formulation = true;
    table->formulation.original_set_dose_size_mg = 30;
    table->formulation.original_volume_mg = 900;
    table->formulation.max_usage_days = 90;

    table->dose_to_rev_count = doseToRev_count;
    for (int i=0; i<table->dose_to_rev_count; i++)
    {
        table->dose_to_rev[i].dose_size_mg = 1.034555 + i;
        table->dose_to_rev[i].dose_size_mg = 2000 + i;
    }
}

void init_rw(RWData *table)
{
    table->has_dose = true;
    table->dose.remaining_volume_mg = 900;
    table->dose.size_mg = 30;

    table->has_dispense = true;
    table->dispense.has_last_dispense_time = true;
    table->dispense.last_dispense_time.seconds = TIME_STAMP;

    table->dispense.has_first_dispense_time = true;
    table->dispense.first_dispense_time.seconds = TIME_STAMP;
    table->dispense.counter = ~0;
    table->dispense.state = 4;
    table->dispense.is_valve_open = true;

    table->has_pairing_info = true;
    table->pairing_info.has_activation_time = true;
    table->pairing_info.activation_time.seconds = TIME_STAMP;
    table->pairing_info.has_ctrl_unit_serial_nr = true;
    memcpy(&table->pairing_info.ctrl_unit_serial_nr.unique_id, &unique_id_rw, sizeof(unique_id_rw));

    table->has_pin_code_config = true;
    table->pin_code_config.enable = true;
    table->pin_code_config.lock_out = true;
    table->pin_code_config.has_false_entry_time = true;
    table->pin_code_config.false_entry_time.seconds = TIME_STAMP;
    table->pin_code_config.pin_code = 999;
}

void init_f_evt(EventService *p_event)
{
    memset(p_event, 0, sizeof(EventService));
    p_event->which_event = EventService_functional_tag;
    p_event->event.functional.has_timestamp = true;
    p_event->event.functional.timestamp.seconds = TIME_STAMP;
    p_event->event.functional.event_type = FUNCTONAL_EVENT_CA_REMOVED;
    p_event->event.functional.event_data.cartridge.has_cartridge_serial_nr = true;
    memcpy(&p_event->event.functional.event_data.cartridge.cartridge_serial_nr.unique_id, &unique_id_ro, sizeof(unique_id_ro));
    p_event->event.functional.which_event_data = FunctionalEvent_cartridge_tag;
    p_event->event.functional.event_data.cartridge.batch_id = ~0;
    p_event->event.functional.event_data.cartridge.dose_size_revs = ~0;
    p_event->event.functional.event_data.cartridge.original_volume_mg = ~0;
    p_event->event.functional.event_data.cartridge.remaining_volume_mg = ~0;
}

void init_d_evt(EventService *p_event)
{
    memset(p_event, 0, sizeof(EventService));
    p_event->which_event = EventService_device_tag;
    p_event->event.device.has_timestamp = true;
    p_event->event.device.timestamp.seconds = TIME_STAMP;
    p_event->event.device.event_type = DEVICE_EVENT_CHARGER_DISCONNECTED;
}

void init_e_evt(ErrorService *p_event)
{
    memset(p_event, 0, sizeof(ErrorService));
    p_event->has_error = true;
    p_event->error.has_timestamp = true;
    p_event->error.timestamp.seconds = TIME_STAMP;
    p_event->error.event_type = ERROR_EVENT_CA_DATA_INCONSISTENT;
    p_event->error.has_cartridge_serial_nr = true;
    memcpy(&p_event->error.cartridge_serial_nr.unique_id, &unique_id_ro, sizeof(unique_id_ro));
    p_event->error.severity = ERROR_SEVERITY_MEDIUM;
}

size_t encode(const void *msg, const pb_msgdesc_t *fields, void *buffer, size_t buffer_size)
{    
    pb_ostream_t stream = pb_ostream_from_buffer(buffer, buffer_size);
	if (!pb_encode(&stream, fields, msg)) {
		printf("Failed to encode msg, %s", PB_GET_ERROR(&stream));
		return -1;
	}
	return stream.bytes_written;
}

bool decode(void *msg, const pb_msgdesc_t *fields, void *buffer, size_t buffer_size)
{
	pb_istream_t stream = pb_istream_from_buffer(buffer, buffer_size);
	if (!pb_decode(&stream, fields, msg)){
		printf("Decoding failed: %s\n", PB_GET_ERROR(&stream));
		return false;
	}

	return true;
}

int main(void)
{
    uint8_t buffer[MAX(ROData_size,EventService_size)];
    ROData ro_encode = ROData_init_default;
    ROData ro_decode = {0};
    RWData rw_encode = RWData_init_default;
    RWData rw_decode = {0};
    int doseToRev_count = 11;
    char unique_id[sizeof(unique_id_rw) + 1] = {0};

    printf("CARTRIDGE TEST\n\n");

    init_ro(&ro_encode, doseToRev_count);
    init_rw(&rw_encode);

    printf("dose_to_rev_count = %d, dose_to_rev[] = %lu, ROData_size = %d\n", ro_encode.dose_to_rev_count, sizeof(ro_encode.dose_to_rev)/sizeof(ro_encode.dose_to_rev[0]), ROData_size);
    size_t ro_size = encode(&ro_encode, ROData_fields, buffer, ROData_size);

    printf("RO random value encoded stream len: %zu\n", ro_size);

    decode(&ro_decode, ROData_fields, buffer, ro_size);
    memcpy(unique_id, ro_decode.property.serial_nr.unique_id, sizeof(unique_id));
	printf("Decoded RO msg | id: %s - max_usage_days: %d - protobuf.version.major %d \n", unique_id, ro_decode.formulation.max_usage_days, ro_decode.property.protobuf_version.major);

    size_t rw_size = encode(&rw_encode, RWData_fields, buffer, RWData_size);

    printf("RW random value encoded stream len: %zu\n", rw_size);

    decode(&rw_decode, RWData_fields, buffer, rw_size);
    memcpy(unique_id, rw_decode.pairing_info.ctrl_unit_serial_nr.unique_id, sizeof(unique_id));
	printf("Decoded RW msg | id: %s - remaining_vol: %f - key %d \n", unique_id, rw_decode.dose.remaining_volume_mg, rw_decode.pin_code_config.pin_code);

    printf("Total bytes used for RO + RW = %zu\n\n", ro_size + rw_size);

    printf("EVENT TEST\n\n");

    EventService event = EventService_init_zero;

    init_f_evt(&event);
    size_t event_size = encode(&event, EventService_fields, buffer, EventService_size);
    printf("Functional event random value encoded stream len: %zu (struct old %zu new %zu)\n", event_size, sizeof(func_event_t), sizeof(FunctionalEvent));

    init_d_evt(&event);
    event_size = encode(&event, EventService_fields, buffer, EventService_size);
    printf("Device event random value encoded stream len: %zu (struct old %zu new %zu)\n", event_size, sizeof(dev_event_t), sizeof(DeviceEvent));

    ErrorService error = ErrorService_init_zero;
    init_e_evt(&error);
    event_size = encode(&error, ErrorService_fields, buffer, ErrorService_size);
    printf("Error event random value encoded stream len: %zu (struct old %zu new %zu)\n", event_size, sizeof(error_log_t), sizeof(ErrorEvent));

    return 0;
}
