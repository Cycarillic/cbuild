# USAGE
## READ BEFORE USAGE
Cbuild is extremely basic in its current form and is not that secure to use. It exists merely as an example of a 'no-build concept' system.

## Terminology
### Flags
cbuild flags can be defined using the `Flag` typedef struct. This struct stores the number of flags and array of strings i.e flags.
You can populate the flags in your Flag struct using the `cbuildFlags(Flags *f, const char **srcFlags, int num)` function.
### Sources
Source files are similar to the Flag struct, if not identical. The `Source` struct is designed to hold your project's source file data. 
They can be populated using the `cbuildSources(Sources *s, const char **srcSource, int num)` (outdated) or `cbuildAddSources(Build *b, const char* str)` function. It is recommended to use the `cbuildAddSources(...)` function.
### Build data
All the Flags, source files and compiler information (Everything related to your project) is stored in a single object, i.e the Build struct (let's call it for now build). Once you have all the definitions ready,
you can store all of it in build using `cbuildCreateBuildDef(Compiler c, Sources s, Flags f)`.


## Building using cbuild
Now that your familiar with the cbuild terminology and how they work, we can move onto the next step i.e building the project.

### Creating implementation file
The file responsible for building should be located in the same folder in which `cbuild.h` is located.
The `implementation.c` file will contain all the build data for your project.

Now all we need to do is create a `Build` object which will hold all the project's build data. Then fill in our data using helper functions provided by cbuild.
After we create the build object, we define Sources and flags to be used along with the compiler.
in the main function:
```
int main()
{
  Build b; //This will be our build object

  Sources s;
  Flags f;
  Compiler c;
}
```

