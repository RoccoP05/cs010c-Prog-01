# Programming Assignment 1 — UFO Sighting Search: Linear vs. Binary Search

Compares linear search against sort + binary search for counting how many query "signatures" (derived from a sighting's speed and brightness, `ceil(speed * brightness / 10)`) appear in a dataset of UFO sightings, and times both approaches.

See [`report.md`](report.md) for the full write-up, methodology, and results.

## Files

- `sighting_search.cc` — `Sighting` class, `LinearSearch`, `BinarySearch`, a `Timer` helper, and the `main` driver.
- `report.md` — performance analysis and discussion.
- `create_dataset.py` — placeholder for dataset generation (unused).
- `Makefile` — builds the `sighting_search` binary.

## Build & run

```
make
./sighting_search <sighting_file.dat> <signature_file.dat> <result_file.dat>
```
