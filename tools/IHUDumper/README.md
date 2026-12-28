# IHUDumper image modes

Select **Images** for mounted partitions and **Gzip** for image output. Gzip also
applies to raw disks selected in the source list. Each numbered gzip file
contains up to 32 MiB of image data before compression. The space required
depends on the source bytes. Used-space figures do not predict gzip size
because free filesystem blocks can still contain old data.

Use **Raw** for uncompressed image parts or to resume an earlier raw image
dump. Raw parts can take up to 1 GiB each. **Normal** removes the per-read
delay and runs the dump worker at Windows CE priority 0 (the highest). **Gentle** uses low priority and pauses between reads.

When a part runs out of space, the dumper discards the unfinished attempt and
retries that part after you free space or replace the USB drive. Keep the
completed parts. To resume a multi-drive dump after exiting, start with the
most recent drive that has the combined progress file and select the same
sources and image format.

To reconstruct a compressed partition, collect the numbered files for that
one image in a directory. Check their sector ranges and SHA-256 hashes against
the manifest files on the source USB drives. The manifest records the size
and hash of the stored gzip file and the logical image sector range. Rows
marked `unreadable` describe sectors that were replaced with zeros.

Feed the parts to a gzip decoder in numeric order. For example, with GNU gzip
in Bash, this streams the parts into a raw image on a destination with enough
space.

```bash
gzip -dc HDD2.img.*.gz > HDD2.img
```

The six-digit part numbers keep a single image's files in order when sorted by
filename. You can also decompress an individual part to inspect a range.
