using System;
using System.IO;

namespace Prebuild
{
    internal class Program
    {
        static void Main(string[] args)
        {
            if (args.Length == 0)
                return;

            string workingDir = args[0];
            string buildHeader = Path.Combine(workingDir, "build.h");

            if (!File.Exists(buildHeader))
                File.WriteAllText(buildHeader, "\"0\"");

            uint build = uint.Parse(File.ReadAllText(buildHeader).Replace("\"", ""));
            build++;

            File.WriteAllText(buildHeader, $"\"{build}\"");
        }
    }
}
