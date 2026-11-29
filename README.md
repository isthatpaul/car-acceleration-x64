## LBYARCH MCO 2

1. Go to dir where build.bat is

2. Run: `.\build.bat`

3. Check assignment's sample: `.\build\car-acceleration.exe --sample`

   Expected:

   ```text
   Acceleration (m/s^2):
   2
   3
   5
   Correctness: PASS (C and NASM compared; expected 2, 3, 5).
   ```

4. Test own input: `.\build\car-acceleration.exe`

5. Run the required benchmarks: `.\build\car-acceleration.exe --benchmark`