import glob
import re
total_lines = 0
covered_lines = 0
total_functions = 0
covered_functions = 0
total_branches = 0
covered_branches = 0

for filename in glob.glob("*.cpp.gcov"):
    with open(filename, "r") as file:
        for line in file:
            match = re.match(r"^\s*(#####|=====|\d+):", line)
            if match:
                total_lines += 1
                if match.group(1).isdigit() and int(match.group(1)) > 0:
                    covered_lines += 1
            if line.startswith("function "):
                total_functions += 1

                match = re.search(r"called (\d+)", line)

                if match and int(match.group(1)) > 0:
                    covered_functions += 1
            if re.match(r"^\s*branch\s+\d+", line):
                total_branches += 1

                match = re.search(r"taken (\d+)", line)

                if match and int(match.group(1)) > 0:
                    covered_branches += 1

print("\nOverall Coverage Summary\n")

if total_lines > 0:
    print("Line coverage: {:.2f}%".format(
        covered_lines / total_lines * 100))

if total_functions > 0:
    print("Function coverage: {:.2f}%".format(
        covered_functions / total_functions * 100))

if total_branches > 0:
    print("Branch coverage: {:.2f}%".format(
        covered_branches / total_branches * 100))
