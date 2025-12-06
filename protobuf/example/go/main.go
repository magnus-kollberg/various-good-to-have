package main

import (
	"time"

	"github.com/sirupsen/logrus"
	"gitlab.com/svensson/common/common-device-data-models.git/generated/go/CA0101001"
	"gitlab.com/svensson/common/common-device-data-models.git/generated/go/common"
	"gitlab.com/svensson/common/common-device-data-models.git/generated/go/services"
	"google.golang.org/protobuf/proto"
)

func main() {
	check_CA0101001()
	check_ca()
	check_some_common_types()
	check_service()
	parsing_oneof()
}

func check_ca() {
	ca := &services.CartridgeInformation{
		Ca: &services.CartridgeInformation_CA0101001{
			CA0101001: &CA0101001.CartridgeDataTable{
				Readonlydata: &CA0101001.ROData{
					Property: &common.CartridgeProperty{SerialNr: &common.SerialNr{UniqueId: []byte("cde478")}},
				},
			},
		},
	}
	uniqueId := ca.GetCA0101001().GetReadonlydata().GetProperty().GetSerialNr().GetUniqueId()
	logrus.Infof("ca: %+v", ca)
	logrus.Infof("c: %+v", uniqueId)

	doseSize := ca.GetCA0101001().GetReadwritedata().GetDose().GetSize()
	logrus.Infof("d: %+v", doseSize)
	nr := string(ca.GetCA0101001().GetReadonlydata().GetProperty().GetSerialNr().GetUniqueId())
	logrus.Info(nr)
}

func check_CA0101001() {
	ca := CA0101001.CartridgeDataTable{
		Readonlydata: &CA0101001.ROData{
			Property: &common.CartridgeProperty{SerialNr: &common.SerialNr{UniqueId: []byte("abc13")}},
		},
	}
	logrus.Infof("ca: %+v", ca.Readonlydata)
}

func check_service() {
	dms := services.CartridgeInformation{
		Ca: &services.CartridgeInformation_CA0101001{
			CA0101001: &CA0101001.CartridgeDataTable{
				Readonlydata: &CA0101001.ROData{
					Property: &common.CartridgeProperty{SerialNr: &common.SerialNr{UniqueId: []byte("cde478")}},
				},
			},
		},
	}
	logrus.Infof("ca: %+v", dms.Ca)

	event := services.EventService{
		Event: &services.EventService_Device{
			Device: &services.DeviceEvent{
				Timestamp: &common.Time{Seconds: time.Now().Unix()},
				EventType: common.DEVICE_EVENT_CHARGER_CONNECTED,
			},
		},
	}
	logrus.Infof("event: %+v", event.Event)
}

func check_some_common_types() {
	t := common.Time{Seconds: time.Now().Unix()}
	logrus.Infof("time %d - %s", t.Seconds, time.Unix(t.Seconds, 0))
	logrus.Infof("first dose: %s-%d", common.DOSE_STATUS_FIRST, common.DOSE_STATUS_FIRST)
}

func parsing_oneof() {
	event := services.EventService{
		Event: &services.EventService_Dispense{
			Dispense: &services.DispenseEvent{
				Timestamp: &common.Time{Seconds: time.Now().Unix()},
				Cartridge: &services.CartridgeEventData{
					CartridgeSerialNr: &common.SerialNr{UniqueId: []byte("cde478")},
				},
				DispenseTimeMs: uint32(123),
				DoseStatus:     common.DOSE_STATUS_FIRST,
			},
		},
	}
	stream, err := proto.Marshal(&event)
	if err != nil {
		logrus.Panicf("marshal err, %s", err)
	}
	logrus.Warnf("stream: %x - content %+v", stream, &event)

	msg := &services.EventService{}
	if err := proto.Unmarshal(stream, msg); err != nil {
		logrus.Panicf("unmarshal err, %s", err)
	}

	switch eventType := event.Event.(type) {
	case *services.EventService_Dispense:
		logrus.Infof("event is op type Dispense. %+v", eventType.Dispense)
	default:
		logrus.Fatal("unsupported event")
	}

}
