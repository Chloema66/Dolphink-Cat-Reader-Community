from pathlib import Path
p=Path("upstream/main/application.cc")
src=p.read_text()
old="        if (ota_->HasNewVersion()) {\n            if (UpgradeFirmware(ota_->GetFirmwareUrl(), ota_->GetFirmwareVersion())) {\n                return;  // This line will never be reached after reboot\n            }\n            // If upgrade failed, continue to normal operation\n        }\n\n"
if src.count(old)!=1: raise SystemExit("Unexpected upstream OTA path")
p.write_text(src.replace(old,'''        if (ota_->HasNewVersion()) {
            ESP_LOGI(TAG, "Cat Reader: stock firmware update available, automatic install deferred");
        }

'''))

