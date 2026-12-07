package com.floridamobile.game

import android.app.Activity
import android.content.Intent
import android.database.Cursor
import android.net.Uri
import android.os.Bundle
import android.provider.DocumentsContract
import android.view.Gravity
import android.view.View
import android.widget.Button
import android.widget.FrameLayout
import android.widget.TextView
import android.opengl.GLSurfaceView
import android.opengl.GLES30
import java.io.File
import java.io.FileOutputStream
import java.util.concurrent.Executors
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class MainActivity : Activity() {
    private external fun nativeCreate(): Boolean
    private external fun nativeResize(w: Int, h: Int)
    private external fun nativeRender()
    private external fun nativeDestroy()
    private external fun nativeScanGameData(path: String): String

    private lateinit var surface: GLSurfaceView
    private lateinit var status: TextView
    private lateinit var importButton: Button
    private val io = Executors.newSingleThreadExecutor()
    private var nativeStarted = false
    private val pickGameFolder = 4107

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.decorView.systemUiVisibility = (
            View.SYSTEM_UI_FLAG_FULLSCREEN or
            View.SYSTEM_UI_FLAG_HIDE_NAVIGATION or
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
        )
        System.loadLibrary("florida_native")

        surface = GLSurfaceView(this).apply {
            setEGLContextClientVersion(3)
            setRenderer(object : GLSurfaceView.Renderer {
                override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
                    GLES30.glClearColor(0.025f, 0.035f, 0.05f, 1f)
                    nativeStarted = nativeCreate()
                }
                override fun onSurfaceChanged(gl: GL10?, w: Int, h: Int) {
                    GLES30.glViewport(0, 0, w, h)
                    nativeResize(w, h)
                }
                override fun onDrawFrame(gl: GL10?) {
                    GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT or GLES30.GL_DEPTH_BUFFER_BIT)
                    nativeRender()
                }
            })
            renderMode = GLSurfaceView.RENDERMODE_CONTINUOUSLY
        }

        val root = FrameLayout(this)
        root.addView(surface, FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT,
            FrameLayout.LayoutParams.MATCH_PARENT
        ))

        importButton = Button(this).apply {
            text = "IMPORT GTA SA DATA"
            setOnClickListener { openGameFolderPicker() }
        }
        val buttonParams = FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.WRAP_CONTENT,
            FrameLayout.LayoutParams.WRAP_CONTENT,
            Gravity.TOP or Gravity.START
        ).apply { setMargins(16, 16, 16, 8) }
        root.addView(importButton, buttonParams)

        status = TextView(this).apply {
            text = "Select the GTA San Andreas game-data folder to begin."
            setTextColor(0xFFFFFFFF.toInt())
            textSize = 12f
            setPadding(12, 8, 12, 8)
            setBackgroundColor(0x99000000.toInt())
        }
        val statusParams = FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT,
            FrameLayout.LayoutParams.WRAP_CONTENT,
            Gravity.BOTTOM
        ).apply { setMargins(12, 8, 12, 16) }
        root.addView(status, statusParams)
        setContentView(root)
    }

    private fun openGameFolderPicker() {
        val intent = Intent(Intent.ACTION_OPEN_DOCUMENT_TREE).apply {
            addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)
            addFlags(Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION)
        }
        startActivityForResult(intent, pickGameFolder)
    }

    @Deprecated("Uses the platform folder picker for broad Android compatibility")
    override fun onActivityResult(requestCode: Int, resultCode: Int, data: Intent?) {
        super.onActivityResult(requestCode, resultCode, data)
        if (requestCode != pickGameFolder || resultCode != Activity.RESULT_OK) return
        val treeUri = data?.data ?: return
        val takeFlags = data.flags and (
            Intent.FLAG_GRANT_READ_URI_PERMISSION or Intent.FLAG_GRANT_WRITE_URI_PERMISSION
        )
        try {
            contentResolver.takePersistableUriPermission(treeUri, takeFlags)
        } catch (_: SecurityException) {
            // The picker may grant a transient read permission on some providers.
        }
        importButton.isEnabled = false
        status.text = "Importing data and model archives. Large archives may take a while."
        io.execute {
            try {
                val destination = File(getExternalFilesDir(null) ?: filesDir, "gameData")
                destination.mkdirs()
                copyRequiredFolders(treeUri, destination)
                val report = nativeScanGameData(destination.absolutePath)
                runOnUiThread {
                    status.text = report
                    importButton.isEnabled = true
                }
            } catch (e: Exception) {
                runOnUiThread {
                    status.text = "Import failed: ${e.message ?: "unknown error"}"
                    importButton.isEnabled = true
                }
            }
        }
    }

    private fun copyRequiredFolders(treeUri: Uri, destination: File) {
        val rootId = DocumentsContract.getTreeDocumentId(treeUri)
        val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, rootId)
        var foundData = false
        var foundModels = false
        contentResolver.query(
            childrenUri,
            arrayOf(DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                DocumentsContract.Document.COLUMN_MIME_TYPE),
            null, null, null
        )?.use { cursor ->
            while (cursor.moveToNext()) {
                val name = cursor.getString(1) ?: continue
                val mime = cursor.getString(2) ?: continue
                if (mime != DocumentsContract.Document.MIME_TYPE_DIR) continue
                if (name.equals("data", true)) {
                    foundData = true
                    copyDirectory(treeUri, cursor.getString(0), File(destination, name))
                } else if (name.equals("models", true)) {
                    foundModels = true
                    copyDirectory(treeUri, cursor.getString(0), File(destination, name))
                }
            }
        }
        if (!foundData || !foundModels) {
            throw IllegalStateException("Selected folder must contain both data/ and models/ directories.")
        }
    }

    private fun copyDirectory(treeUri: Uri, directoryId: String, output: File) {
        if (!output.exists() && !output.mkdirs()) {
            throw IllegalStateException("Cannot create ${output.name} directory.")
        }
        val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, directoryId)
        contentResolver.query(
            childrenUri,
            arrayOf(DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                DocumentsContract.Document.COLUMN_MIME_TYPE),
            null, null, null
        )?.use { cursor ->
            while (cursor.moveToNext()) {
                val id = cursor.getString(0) ?: continue
                val name = cursor.getString(1) ?: continue
                val mime = cursor.getString(2) ?: continue
                if (name == "." || name == "..") continue
                if (mime == DocumentsContract.Document.MIME_TYPE_DIR) {
                    copyDirectory(treeUri, id, File(output, name))
                } else {
                    copyFile(treeUri, id, File(output, name))
                }
            }
        }
    }

    private fun copyFile(treeUri: Uri, documentId: String, output: File) {
        val documentUri = DocumentsContract.buildDocumentUriUsingTree(treeUri, documentId)
        val input = contentResolver.openInputStream(documentUri)
            ?: throw IllegalStateException("Cannot read ${output.name}.")
        input.use { source ->
            FileOutputStream(output).use { target ->
                val buffer = ByteArray(1024 * 1024)
                while (true) {
                    val count = source.read(buffer)
                    if (count < 0) break
                    target.write(buffer, 0, count)
                }
                target.fd.sync()
            }
        }
    }

    override fun onPause() {
        surface.onPause()
        super.onPause()
    }

    override fun onResume() {
        super.onResume()
        surface.onResume()
    }

    override fun onDestroy() {
        if (nativeStarted) nativeDestroy()
        io.shutdown()
        super.onDestroy()
    }
}
