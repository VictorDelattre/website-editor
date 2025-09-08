# How to contribute
If you want to help with the development of Website Editor, please observe the following rules.

## Installing the project
See the [INSTALL](https://gitlab.com/stage-2023/website-editor/-/blob/main/INSTALL.md) file for detailed instructions on how to get Website Editor running on various platforms.

## Generating the documentation
To generate the documentation of the application, navigate to its root directory and run this command:
```console
$ doxygen Doxyfile
```

## Coding rules
- Document your code using the [Qt style for Doxygen](https://www.doxygen.nl/manual/docblocks.html).
- Use the [DM C++ coding style](https://developer.lsst.io/cpp/style.html) with tabs for indentation.
- Follow a naming scheme that is consistent with the existing code.
- Use **const** as often as possible (both for local variables and method signatures).
- Remember to use `tr()` for translateable texts.
- Avoid long lines but also try not to break up if-statements etc.
- Try to keep a proper order of methods in the source file (check existing code in case of doubt).

## Submitting code
- Make sure you have a [Gitlab account](https://www.gitlab.com/users/sign_up).
- Make sure you have a [Asana account](https://asana.com/create-account).
- Ensure that nobody is currently working on the selected task (check if someone is assigned to the asana task).
- Fork the repository on GitLab.
- Create a branch just for that task strictly following asana's task name.
- Submit your changes as a merge request so they can be reviewed.
- Patiently wait for the review.
