# Segmentation Faults

[Segfaults](https://en.wikipedia.org/wiki/Segmentation_fault) are a failure condition that occurs when the program tries to read memory that it doesn't have access to. Most of the time, this means a [pointer](<https://en.wikipedia.org/wiki/Pointer_(computer_programming)>) that should have pointed to data actually pointed to [`NULL`](https://en.wikipedia.org/wiki/Null_pointer). A segfault is similar to the `NullPointerException` in Java.

Unfortunately, it is not possible (as far as I know) to capture usable debug information after a segmentation fault, so all you will see is this:

```
Segmentation fault (core dumped).
```

## Causes

In the simplest case, it may be possible that an explicitly null reference is being passed to the function. That should be pretty clear just by looking at the code.

In other cases, it is likely a lifetime issue, which will probably be much harder to debug. When the rust compiler believes a value will no longer be used, it generates code to [drop](https://doc.rust-lang.org/book/ch15-03-drop.html) it. If data still exists that referenced that dropped data, a segfault will occur when it is used.

The safe wrappers do their best to prevent this from happening, for example by tying the lifetime of a configurator to its motor. Unfortunately, they aren't always perfect.

One binding that is specifically of note is the NetworkTables binding. The `NetworkTablesTopic` type should have its lifetime bound to the `NetworkTablesInstance` type, and the `NetworkTablesPublisher` to its topic. To prevent complexity with internal references (fields that reference other data in the same struct) in the `Logger` system, and because these are generally not used by the end-user, these lifetimes don't exist. If you are using these manually, make sure that the instance is not dropped before the topic.

Another possible culprit is the CTRE or REV bindings to devices and their configurators. The configurator bindings are vast and deal with many types of data, often with two layers of bindings. If you have the stack trace, it should be fairly easy to tell if this is the problem.

Hopefully one of these helped. I will be adding more if I encounter more problems as the library goes through more testing.
