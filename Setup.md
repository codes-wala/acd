# How to Set Up and Run JFLAP 7.1 on Windows

**Subject:** Automata and Compiler Design (ACD)  
**Operating system:** Windows 10 / 11

## 1. Check whether Java is installed

Press `Win + R`, type `cmd`, and press Enter to open Command Prompt (CMD).

Run these commands separately:

```cmd
java -version
javac -version
```

- `java` runs Java applications.
- `javac` is the Java compiler and is included in the Java Development Kit (JDK).

Example output (your version may differ):

```text
java version "21.0.x"
javac 21.0.x
```

If both commands display versions, skip to Step 3. If `java` works but `javac` does not, Java may still be sufficient to run JFLAP; install or configure a JDK if you also need the compiler. If neither works, follow Step 2.

## 2. Install the JDK (if required)

1. Visit the official [Oracle Java Downloads page](https://www.oracle.com/java/technologies/downloads/).
2. Select JDK 21 (LTS), or another suitable supported JDK. JDK 21 is a suggested starting point, not a specific JFLAP requirement.
3. Select **Windows** and download the **x64 Installer (.exe or .msi)** for a typical Intel/AMD 64-bit PC. For ARM-based PCs, choose a compatible distribution and architecture.
4. Run the installer and complete the installation. Administrator permission may be required.
5. Close CMD and open a new CMD window.
6. Verify the installation:

```cmd
java -version
javac -version
```

### Configure PATH if Java is not recognized

If the JDK is installed but CMD cannot find it:

1. Search Windows for **Edit the system environment variables**.
2. Open it and select **Environment Variables**.
3. Under user variables (or system variables if authorized), create `JAVA_HOME` with the actual JDK installation directory, for example:

```text
C:\Program Files\Java\jdk-21
```

4. Edit the `Path` variable and add this entry (do not delete existing entries):

```text
%JAVA_HOME%\bin
```

5. Click OK on all windows, reopen CMD, and run:

```cmd
java -version
javac -version
where java
where javac
```

If multiple Java installations appear, check that the intended JDK is being used. On a college computer, ask the lab administrator if installation or configuration is restricted.

## 3. Download JFLAP 7.1

1. Open the [official JFLAP download page](https://www.jflap.org/jflaptmp/).
2. Download **JFLAP7.1.jar** ([direct JAR link](https://www.jflap.org/jflaptmp/july27-18/JFLAP7.1.jar)).
3. Save the file in your Downloads folder.

JFLAP is distributed as a Java Archive (`.jar`). No separate JFLAP installation or compilation is required. Do not extract the JAR file.

## 4. Launch JFLAP using Command Prompt

Open CMD and navigate to Downloads:

```cmd
cd /d "%USERPROFILE%\Downloads"
dir JFLAP*.jar
```

Run:

```cmd
java -jar JFLAP7.1.jar
```

The JFLAP graphical interface should open. You can now select Finite Automaton, Regular Expression, Grammar, Pushdown Automaton, Turing Machine, etc.

If the file is stored elsewhere, use its actual full path in quotes:

```cmd
java -jar "C:\Users\YourName\Downloads\JFLAP7.1.jar"
```

Replace `YourName` with your Windows username and adjust the path if necessary.

### Alternative: PowerShell

If you are using PowerShell instead of CMD:

```powershell
cd "$env:USERPROFILE\Downloads"
Get-ChildItem JFLAP*.jar
java -jar .\JFLAP7.1.jar
```

### Alternative: Double-click the JAR

If Windows has associated `.jar` files with Java, double-click `JFLAP7.1.jar` in File Explorer. If this does not work, use the CMD method, which also displays error messages.

## 5. Common errors and solutions

| Error | Solution |
| --- | --- |
| `'java' is not recognized` | Install the JDK or correct PATH, then reopen CMD. |
| `'javac' is not recognized` | Check whether a full JDK is installed and its `bin` directory is on PATH. JFLAP itself does not require `javac`. |
| `Unable to access jarfile JFLAP7.1.jar` | Check the folder and exact filename using `dir JFLAP*.jar`. Use the full path if necessary. |
| `Invalid or corrupt jarfile` | Download the JAR again from the official website. |
| `UnsupportedClassVersionError` | Check the active Java version and use an appropriate newer JDK. |
| JFLAP does not open or throws a Java exception | Read the error in CMD. JFLAP 7.1 is older software; if necessary, try another compatible Java version approved by your lab. |

## 6. Quick revision for the practical exam

If Java and JFLAP are already available, these are the essential CMD commands:

```cmd
java -version
javac -version
cd /d "%USERPROFILE%\Downloads"
dir JFLAP*.jar
java -jar JFLAP7.1.jar
```

Once the JFLAP main window opens, the setup is complete.

## References

- [Official JFLAP downloads](https://www.jflap.org/jflaptmp/)
- [Oracle Java downloads](https://www.oracle.com/java/technologies/downloads/)
- [Oracle JDK 21 Windows installation guide](https://docs.oracle.com/en/java/javase/21/install/installation-jdk-microsoft-windows-platforms.html)
- [Microsoft: Get started with Java on Windows](https://learn.microsoft.com/windows/dev-environment/java/)

*Note: These instructions are based on the official documentation; they have not been executed on your specific Windows PC.*
