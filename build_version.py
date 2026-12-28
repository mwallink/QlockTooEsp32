import subprocess

Import("env")

version = subprocess.check_output(
    ["git", "describe", "--always", "--dirty", "--tags"],
    cwd=env.subst("$PROJECT_DIR"),
    text=True,
).strip()
env.Append(CPPDEFINES=[("VERSION_INFO", version)])
