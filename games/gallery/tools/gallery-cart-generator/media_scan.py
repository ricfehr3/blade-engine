import zipfile
import glob
import os

def find_jpg_files(mount_path: str) -> list[str]:
    if not os.path.isdir(mount_path):
        raise FileNotFoundError(f"Mount path not found: {mount_path}")

    jpg_files = []
    for root, _, files in os.walk(mount_path):
        for f in files:
            if f.lower().endswith(".jpg"):
                jpg_files.append(os.path.join(root, f))

    return jpg_files

def zip_jpgs(output_dir, zip_path):
    # Get all JPG files in the output directory
    jpg_files = glob.glob(os.path.join(output_dir, "*.JPG"))
    
    with zipfile.ZipFile(zip_path, 'w') as zipf:
        for file in jpg_files:
            arcname = os.path.basename(file)  # only filename in archive
            zipf.write(file, arcname)
    print(f"Zipped {len(jpg_files)} JPGs into {zip_path}")

