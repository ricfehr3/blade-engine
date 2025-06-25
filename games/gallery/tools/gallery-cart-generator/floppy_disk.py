import os
import subprocess
import configparser

class FloppyDisk:
    def __init__(self, config, device_path: str):
        self.config = config
        self.device_path = device_path
        self.mounted = False

    def mount(self):
        os.makedirs(self.config.mount_point, exist_ok=True)
        subprocess.run(["sudo", "mount", self.device_path, self.config.mount_point], check=True)
        self.mounted = True
        print(f"Mounted {self.device_path} to {self.config.mount_point}")

    def unmount(self):
        if self.mounted:
            subprocess.run(["sudo", "umount", self.config.mount_point], check=True)
            self.mounted = False
            print(f"Unmounted {self.config.mount_point}")

            import os

def find_device(config) -> str | None:
    by_id_path = '/dev/disk/by-id'
    if not os.path.isdir(by_id_path):
        raise FileNotFoundError(f"{by_id_path} not found")

    for name in os.listdir(by_id_path):
        if config.model in name:
            full_path = os.path.join(by_id_path, name)
            if os.path.islink(full_path):
                return os.path.realpath(full_path)
    return None
