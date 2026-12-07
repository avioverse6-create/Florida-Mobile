package com.floridamobile.game
import android.app.Activity
import android.os.Bundle
import android.view.View
import android.opengl.GLSurfaceView
import android.opengl.GLES30
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class MainActivity : Activity() {
 private external fun nativeCreate(): Boolean
 private external fun nativeResize(w:Int,h:Int)
 private external fun nativeRender()
 private external fun nativeDestroy()
 private lateinit var surface: GLSurfaceView
 override fun onCreate(savedInstanceState:Bundle?){super.onCreate(savedInstanceState);window.decorView.systemUiVisibility=(View.SYSTEM_UI_FLAG_FULLSCREEN or View.SYSTEM_UI_FLAG_HIDE_NAVIGATION or View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);System.loadLibrary("florida_native");surface=GLSurfaceView(this).apply{setEGLContextClientVersion(3);setRenderer(object:GLSurfaceView.Renderer{override fun onSurfaceCreated(gl:GL10?,config:EGLConfig?){GLES30.glClearColor(0.025f,0.035f,0.05f,1f);nativeCreate()};override fun onSurfaceChanged(gl:GL10?,w:Int,h:Int){GLES30.glViewport(0,0,w,h);nativeResize(w,h)};override fun onDrawFrame(gl:GL10?){GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT or GLES30.GL_DEPTH_BUFFER_BIT);nativeRender()}});renderMode=GLSurfaceView.RENDERMODE_CONTINUOUSLY};setContentView(surface)}
 override fun onPause(){surface.onPause();super.onPause()}
 override fun onResume(){super.onResume();surface.onResume()}
 override fun onDestroy(){nativeDestroy();super.onDestroy()}
}
