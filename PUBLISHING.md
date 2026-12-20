# Publishing and updating

Create a new public repository on GitHub without initializing a README, license or .gitignore. Check that the name is unused. Clone the source locally and set the remote to the new repository URL.

~~~bash
git remote add origin https://github.com/OWNER/PRIME-LABS-PrimeKernel-SM-J250F.git
git push -u origin main
git tag -a fuel-gauge-20261220 -m "PrimeKernel Fuel-gauge source release"
git push origin fuel-gauge-20261220
~~~

If a remote already exists, inspect it with `git remote -v` and confirm ownership before changing anything. Never force-push. To publish an update, review the diff, update the changelog and validation notes, build and test independently, commit the changes, and use a new annotated tag.

~~~bash
git status
git diff
git add <reviewed-files>
git commit -m "Describe the kernel change"
git push origin main
git tag -a NEW-TAG -m "Describe the release"
git push origin NEW-TAG
~~~

On GitHub, open Releases and create a release for the new tag using the matching changelog. For an immutable XDA source link, open the desired commit and copy the URL containing `/tree/COMMIT-HASH` from the repository. Verify that link in a signed-out browser.
